"""Validasi JSON, referensi spesies, dan aturan gameplay tanpa Unreal."""
import json
import math
import pathlib
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
errs = []
documents = {}
for base in (ROOT / "Data", ROOT / "Content/Data"):
    for f in sorted(base.rglob("*.json")):
        try:
            documents[f.relative_to(ROOT).as_posix()] = json.loads(f.read_text())
            print("JSON OK", f.relative_to(ROOT))
        except Exception as e:
            errs.append(f"{f}: {e}")


def records(path, key=None):
    value = documents.get(path)
    if key is not None and isinstance(value, dict):
        value = value.get(key)
    if not isinstance(value, list):
        errs.append(f"{path}: expected a JSON array")
        return []
    return value


def unique_ids(items, path):
    seen = set()
    for index, item in enumerate(items):
        if not isinstance(item, dict) or not isinstance(item.get("id"), str) or not item["id"].strip():
            errs.append(f"{path}[{index}]: missing non-empty id")
            continue
        item_id = item["id"].casefold()
        if item_id in seen:
            errs.append(f"{path}: duplicate id {item['id']}")
        seen.add(item_id)
    return seen


def nonnegative_number(item, key, path, *, positive=False):
    value = item.get(key) if isinstance(item, dict) else None
    finite = isinstance(value, int) or (isinstance(value, float) and math.isfinite(value))
    valid = isinstance(value, (int, float)) and not isinstance(value, bool) and finite and value <= 2147483647 and (value > 0 if positive else value >= 0)
    if not valid:
        errs.append(f"{path}: {key} must be {'positive' if positive else 'non-negative'}")
    return value if valid else None


species_path = "Content/Data/species.json"
species = records(species_path)
unique_ids(species, species_path)
species_ids = {
    "".join(character for character in item["id"].casefold() if character.isalnum())
    for item in species
    if isinstance(item, dict) and isinstance(item.get("id"), str)
}
for index, item in enumerate(species):
    path = f"{species_path}[{index}]"
    if not isinstance(item, dict):
        errs.append(f"{path}: expected object")
        continue
    minimum = nonnegative_number(item, "minWeightKg", path, positive=True)
    maximum = nonnegative_number(item, "maxWeightKg", path, positive=True)
    nonnegative_number(item, "pricePerKg", path)
    for weight in ("rodWeight", "netWeight", "trapWeight"):
        nonnegative_number(item, weight, path)
    if minimum is not None and maximum is not None and maximum < minimum:
        errs.append(f"{path}: maxWeightKg is less than minWeightKg")

for path, key in (("Content/Data/quests.json", None), ("Content/Data/dialogue_quests.json", "quests")):
    quests = records(path, key)
    unique_ids(quests, path)
    for index, quest in enumerate(quests):
        record_path = f"{path}[{index}]"
        if not isinstance(quest, dict):
            errs.append(f"{record_path}: expected object")
            continue
        count_key = "count"
        species_key = "target" if path.endswith("/quests.json") else "species"
        nonnegative_number(quest, count_key, record_path, positive=True)
        reward_key = "reward" if species_key == "target" else "reward_rupiah"
        nonnegative_number(quest, reward_key, record_path)
        if species_key == "species":
            nonnegative_number(quest, "reward_xp", record_path)
        target = quest.get(species_key)
        normalized_target = "".join(character for character in target.casefold() if character.isalnum()) if isinstance(target, str) else ""
        if isinstance(target, str) and normalized_target not in species_ids:
            errs.append(f"{record_path}: unknown species {target}")

recipes_path = "Content/Data/crafting_recipes.json"
recipes = records(recipes_path)
unique_ids(recipes, recipes_path)
for index, recipe in enumerate(recipes):
    path = f"{recipes_path}[{index}]"
    if not isinstance(recipe, dict):
        errs.append(f"{path}: expected object")
        continue
    nonnegative_number(recipe, "seconds", path, positive=True)
    nonnegative_number(recipe, "level", path, positive=True)
    ingredients = recipe.get("ingredients")
    if not isinstance(ingredients, dict) or not ingredients:
        errs.append(f"{path}: ingredients must be a non-empty object")
    else:
        for item, amount in ingredients.items():
            if not isinstance(item, str) or not item or not isinstance(amount, int) or isinstance(amount, bool) or amount <= 0:
                errs.append(f"{path}: ingredient quantities must be positive integers")

upgrades_path = "Content/Data/tool_shop_upgrades.json"
upgrades = documents.get(upgrades_path)
if not isinstance(upgrades, dict) or not isinstance(upgrades.get("items"), list):
    errs.append(f"{upgrades_path}: items must be an array")
else:
    items = upgrades["items"]
    if any(not isinstance(item, str) or not item.strip() for item in items):
        errs.append(f"{upgrades_path}: item ids must be non-empty strings")
    if len({item.casefold() for item in items if isinstance(item, str)}) != len(items):
        errs.append(f"{upgrades_path}: duplicate item id")
    nonnegative_number(upgrades, "max_level", upgrades_path, positive=True)

print("ERROR:", errs if errs else "tidak ada")
sys.exit(1 if errs else 0)
