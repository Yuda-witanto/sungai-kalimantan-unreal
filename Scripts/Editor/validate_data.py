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

npc_path = "Content/Data/npc_village.json"
npcs = records(npc_path)
npc_ids = unique_ids(npcs, npc_path)
for index, npc in enumerate(npcs):
    path = f"{npc_path}[{index}]"
    if not isinstance(npc, dict):
        errs.append(f"{path}: expected object")
        continue
    for key in ("name", "role", "village"):
        if not isinstance(npc.get(key), str) or not npc[key].strip():
            errs.append(f"{path}: {key} must be a non-empty string")
    greetings = npc.get("greetings")
    if not isinstance(greetings, list) or not greetings or any(not isinstance(line, str) or not line.strip() for line in greetings):
        errs.append(f"{path}: greetings must contain non-empty strings")
    schedule = npc.get("schedule", [])
    if not isinstance(schedule, list):
        errs.append(f"{path}: schedule must be an array")
    else:
        for schedule_index, entry in enumerate(schedule):
            entry_path = f"{path}.schedule[{schedule_index}]"
            if not isinstance(entry, dict):
                errs.append(f"{entry_path}: expected object")
                continue
            start = nonnegative_number(entry, "start_hour", entry_path)
            end = nonnegative_number(entry, "end_hour", entry_path)
            if start is not None and start > 24 or end is not None and end > 24:
                errs.append(f"{entry_path}: hours must be in [0, 24]")
            if start is not None and end is not None and end <= start:
                errs.append(f"{entry_path}: end_hour must be after start_hour")
            if not isinstance(entry.get("activity"), str) or not entry["activity"].strip():
                errs.append(f"{entry_path}: activity must be a non-empty string")
    route = npc.get("patrol_route", [])
    if not isinstance(route, list) or any(not isinstance(point, str) or not point.strip() for point in route):
        errs.append(f"{path}: patrol_route must contain non-empty strings")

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
        if path.endswith("dialogue_quests.json"):
            giver = quest.get("giver")
            if not isinstance(giver, str) or giver.casefold() not in npc_ids:
                errs.append(f"{record_path}: unknown NPC giver {giver}")
            dialogue = quest.get("dialogue")
            if not isinstance(dialogue, dict):
                errs.append(f"{record_path}: dialogue must be an object")
            else:
                for line_key in ("offer", "progress", "complete"):
                    if not isinstance(dialogue.get(line_key), str) or not dialogue[line_key].strip():
                        errs.append(f"{record_path}: dialogue.{line_key} must be a non-empty string")
                for line_key in ("low_reputation", "high_reputation"):
                    if line_key in dialogue and (not isinstance(dialogue[line_key], str) or not dialogue[line_key].strip()):
                        errs.append(f"{record_path}: dialogue.{line_key} must be a non-empty string")

branches_path = "Content/Data/world_branches.json"
world = documents.get(branches_path)
if not isinstance(world, dict):
    errs.append(f"{branches_path}: expected an object")
else:
    branches = world.get("branches")
    if not isinstance(branches, list) or not branches or any(not isinstance(item, str) or not item.strip() for item in branches):
        errs.append(f"{branches_path}: branches must contain non-empty strings")
        branch_ids = set()
    else:
        branch_ids = {item.casefold() for item in branches}
        if len(branch_ids) != len(branches):
            errs.append(f"{branches_path}: duplicate branch id")
    unique_ids(world.get("branch_regions", []), f"{branches_path}.branch_regions")
    regions = world.get("branch_regions")
    if not isinstance(regions, list):
        errs.append(f"{branches_path}: branch_regions must be an array")
    else:
        for index, region in enumerate(regions):
            path = f"{branches_path}.branch_regions[{index}]"
            if not isinstance(region, dict):
                errs.append(f"{path}: expected object")
                continue
            if str(region.get("id", "")).casefold() not in branch_ids:
                errs.append(f"{path}: region id must reference a branch")
            if region.get("axis") not in ("x", "y"):
                errs.append(f"{path}: axis must be x or y")
            low, high = region.get("min_cm"), region.get("max_cm")
            for key, value in (("min_cm", low), ("max_cm", high)):
                if value is not None and (isinstance(value, bool) or not isinstance(value, (int, float)) or not math.isfinite(value)):
                    errs.append(f"{path}: {key} must be a finite number or null")
            if low is None and high is None:
                errs.append(f"{path}: region must have a finite bound")
            if low is not None and high is not None and high <= low:
                errs.append(f"{path}: max_cm must be greater than min_cm")
            nonnegative_number(region, "travel_minutes_from_main", path, positive=True)
    streaming = world.get("streaming")
    if not isinstance(streaming, dict):
        errs.append(f"{branches_path}: streaming must be an object")
    else:
        nonnegative_number(streaming, "cell_size_m", branches_path, positive=True)
        nonnegative_number(streaming, "vegetation_cull_m", branches_path, positive=True)
        for key in ("low_foliage_density", "balanced_foliage_density"):
            value = nonnegative_number(streaming, key, branches_path)
            if value is not None and value > 1:
                errs.append(f"{branches_path}: {key} must be in [0, 1]")
    pois = world.get("pois")
    if not isinstance(pois, list) or any(not isinstance(poi, str) or not poi.strip() for poi in pois):
        errs.append(f"{branches_path}: pois must contain non-empty strings")
        poi_ids = set()
    else:
        poi_ids = {poi.casefold().replace(" ", "") for poi in pois}
        if len(poi_ids) != len(pois):
            errs.append(f"{branches_path}: duplicate POI id")
    for index, npc in enumerate(npcs):
        if isinstance(npc, dict) and isinstance(npc.get("patrol_route"), list):
            for point in npc["patrol_route"]:
                normalized_point = "".join(character for character in point.casefold() if character.isalnum()) if isinstance(point, str) else ""
                if normalized_point not in poi_ids:
                    errs.append(f"{npc_path}[{index}]: unknown patrol POI {point}")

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
