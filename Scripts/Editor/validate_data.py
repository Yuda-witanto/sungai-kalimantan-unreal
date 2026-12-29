"""Validasi JSON, referensi spesies, dan aturan gameplay tanpa Unreal."""
import json
import math
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
errs = []
documents = {}


def reject_duplicate_keys(pairs):
    result = {}
    for key, value in pairs:
        if key in result:
            raise ValueError(f"duplicate JSON key {key!r}")
        result[key] = value
    return result


for base in (ROOT / "Data", ROOT / "Content/Data"):
    for f in sorted(base.rglob("*.json")):
        try:
            documents[f.relative_to(ROOT).as_posix()] = json.loads(
                f.read_text(), object_pairs_hook=reject_duplicate_keys
            )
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


localization_path = "Content/Data/localization_id_en.json"
localization = documents.get(localization_path)
if not isinstance(localization, dict) or not isinstance(localization.get("id"), dict) or not isinstance(localization.get("en"), dict):
    errs.append(f"{localization_path}: expected id/en string-table objects")
else:
    id_table, en_table = localization["id"], localization["en"]
    if not id_table or set(id_table) != set(en_table):
        errs.append(f"{localization_path}: ID and EN keys must be non-empty and identical")
    for language, table in (("id", id_table), ("en", en_table)):
        for key, value in table.items():
            if not isinstance(key, str) or not key.strip() or not isinstance(value, str) or not value.strip():
                errs.append(f"{localization_path}: {language} entries require non-empty string keys and values")

accessibility_path = "Content/Data/accessibility.json"
accessibility = documents.get(accessibility_path)
if not isinstance(accessibility, dict):
    errs.append(f"{accessibility_path}: expected an object")
else:
    scales = accessibility.get("text_scale")
    if not isinstance(scales, list) or not scales or any(
        isinstance(scale, bool) or not isinstance(scale, (int, float)) or not math.isfinite(scale) or not 1 <= scale <= 1.5
        for scale in scales
    ):
        errs.append(f"{accessibility_path}: text_scale values must be in [1, 1.5]")
    for key in ("high_contrast", "one_hand", "reduce_motion", "subtitles", "vibration", "battery_saver"):
        if not isinstance(accessibility.get(key), bool):
            errs.append(f"{accessibility_path}: {key} must be boolean")

audio_path = "Content/Data/audio_events.json"
audio_events = records(audio_path)
audio_ids = set()
types_path = ROOT / "Source/SungaiKalimantan/SKTypesStage3.h"
audio_enum_match = re.search(r"enum\s+class\s+ESKAudioEvent\s*:\s*uint8\s*\{([^}]*)\}", types_path.read_text())
audio_enum_ids = {
    value.strip().split("=")[0].strip()
    for value in audio_enum_match.group(1).split(",")
    if value.strip()
} if audio_enum_match else set()
if not audio_enum_ids:
    errs.append(f"{types_path.relative_to(ROOT)}: ESKAudioEvent enum missing")
for index, event in enumerate(audio_events):
    path = f"{audio_path}[{index}]"
    if not isinstance(event, dict):
        errs.append(f"{path}: expected object")
        continue
    event_id = event.get("event")
    if not isinstance(event_id, str) or not event_id.strip() or event_id.casefold() in audio_ids:
        errs.append(f"{path}: missing or duplicate event id")
    else:
        audio_ids.add(event_id.casefold())
    if isinstance(event_id, str) and event_id not in audio_enum_ids:
        errs.append(f"{path}: event does not reference an ESKAudioEvent value")
    if event.get("bus") not in ("Ambience", "SFX", "Dialogue"):
        errs.append(f"{path}: bus must be Ambience, SFX, or Dialogue")
    if not isinstance(event.get("loop"), bool):
        errs.append(f"{path}: loop must be boolean")
    if not isinstance(event.get("metasound_placeholder"), str) or not event["metasound_placeholder"].strip():
        errs.append(f"{path}: metasound_placeholder must be non-empty")
    elif not event["metasound_placeholder"].startswith("MSK_"):
        errs.append(f"{path}: metasound_placeholder must use the MSK_ prefix")
    if not isinstance(event.get("source"), str) or not event["source"].strip():
        errs.append(f"{path}: source must be non-empty")

achievement_path = "Content/Data/encyclopedia_achievements.json"
achievement_records = records(achievement_path, "achievements")
unique_ids(achievement_records, achievement_path)
for index, achievement in enumerate(achievement_records):
    path = f"{achievement_path}.achievements[{index}]"
    if not isinstance(achievement, dict):
        errs.append(f"{path}: expected object")
        continue
    if achievement.get("category") not in ("exploration", "quest", "market", "conservation", "fishing"):
        errs.append(f"{path}: unsupported category")
    nonnegative_number(achievement, "threshold", path, positive=True)
    nonnegative_number(achievement, "reward_rupiah", path)
world_for_exploration = documents.get("Content/Data/world_branches.json")
if isinstance(world_for_exploration, dict):
    branch_regions = world_for_exploration.get("branch_regions")
    explorer = next((item for item in achievement_records if isinstance(item, dict) and item.get("id") == "PenjelajahSungai"), None)
    if isinstance(branch_regions, list) and isinstance(explorer, dict):
        reachable_regions = len(branch_regions) + 1
        if isinstance(explorer.get("threshold"), (int, float)) and explorer["threshold"] > reachable_regions:
            errs.append(f"{achievement_path}: PenjelajahSungai threshold exceeds reachable region count")

minimap_path = "Content/Data/minimap_markers.json"
minimap_markers = records(minimap_path)
unique_ids(minimap_markers, minimap_path)
for index, marker in enumerate(minimap_markers):
    path = f"{minimap_path}[{index}]"
    if not isinstance(marker, dict):
        errs.append(f"{path}: expected object")
        continue
    if not isinstance(marker.get("label"), str) or not marker["label"].strip():
        errs.append(f"{path}: label must be non-empty")
    for key in ("x", "y"):
        value = marker.get(key)
        if isinstance(value, bool) or not isinstance(value, (int, float)) or not math.isfinite(value):
            errs.append(f"{path}: {key} must be finite")
    marker_id = marker.get("id")
    if isinstance(marker_id, str) and isinstance(localization, dict) and f"minimap_{marker_id}" not in localization.get("id", {}):
        errs.append(f"{path}: minimap marker has no ID localization key")

tutorial_path = "Content/Data/tutorial.json"
tutorial = documents.get(tutorial_path)
expected_tutorial_steps = {"move", "look_river", "cast", "wait_bite", "hook_reel", "throw_net", "place_bubu", "collect_bubu", "sell_market", "drive_klotok"}
if not isinstance(tutorial, dict) or not isinstance(tutorial.get("steps"), list):
    errs.append(f"{tutorial_path}: steps must be an array")
elif set(tutorial["steps"]) != expected_tutorial_steps or len(tutorial["steps"]) != len(expected_tutorial_steps):
    errs.append(f"{tutorial_path}: steps must contain each onboarding action exactly once")
if isinstance(tutorial, dict) and (tutorial.get("language") != "id" or not isinstance(tutorial.get("skippable"), bool) or tutorial.get("skippable") is not True or
   tutorial.get("onboarding_target_minutes") != 5 or tutorial.get("contextual_help") is not True):
    errs.append(f"{tutorial_path}: onboarding must target five minutes, default to ID, include contextual help, and be skippable")
elif isinstance(tutorial, dict) and isinstance(localization, dict):
    tutorial_keys = {f"tutorial_{step}" for step in tutorial["steps"]}
    missing_tutorial_keys = tutorial_keys - set(localization["id"])
    if missing_tutorial_keys:
        errs.append(f"{tutorial_path}: missing localization keys {sorted(missing_tutorial_keys)}")

visual_path = "Content/Data/visual_profiles.json"
visuals = documents.get(visual_path)
visual_profile_names = {"low30", "balanced30", "high60"}
if not isinstance(visuals, dict) or visuals.get("schema_version") != 1 or visuals.get("world_seed") != 20261230:
    errs.append(f"{visual_path}: schema_version 1 and deterministic world_seed 20261230 are required")
else:
    materials = visuals.get("materials")
    if not isinstance(materials, dict) or set(materials) != {"water", "mud", "wood", "foliage", "boat"}:
        errs.append(f"{visual_path}: materials must define water, mud, wood, foliage, and boat")
    elif any(
        not isinstance(material, dict)
        or not isinstance(material.get("color"), list)
        or len(material["color"]) != 3
        or any(isinstance(c, bool) or not isinstance(c, (int, float)) or not math.isfinite(c) or not 0 <= c <= 1 for c in material["color"])
        or not isinstance(material.get("roughness"), (int, float))
        or isinstance(material.get("roughness"), bool)
        or not 0 <= material["roughness"] <= 1
        for material in materials.values()
    ):
        errs.append(f"{visual_path}: material colors must be RGB in [0,1] and roughness in [0,1]")
    if isinstance(materials, dict) and isinstance(materials.get("water"), dict):
        water = materials["water"]
        absorption = water.get("absorption_per_m")
        if not isinstance(absorption, list) or len(absorption) != 3 or any(
            isinstance(c, bool) or not isinstance(c, (int, float)) or not math.isfinite(c) or c <= 0 for c in absorption
        ):
            errs.append(f"{visual_path}: water absorption_per_m must contain three positive finite values")
        water_color = water.get("color")
        if isinstance(water_color, list) and len(water_color) == 3 and water_color[2] > water_color[0]:
            errs.append(f"{visual_path}: peat water must remain amber/brown, not blue")
    profiles = visuals.get("profiles")
    if not isinstance(profiles, dict) or set(profiles) != visual_profile_names:
        errs.append(f"{visual_path}: profiles must contain low30, balanced30, and high60 exactly")
    else:
        for name, profile in profiles.items():
            path = f"{visual_path}.profiles.{name}"
            if not isinstance(profile, dict):
                errs.append(f"{path}: expected object")
                continue
            for key, low, high in (
                ("resolution_scale", 50, 100), ("fps", 15, 60), ("shadow", 0, 3),
                ("foliage_percent", 0, 100), ("view_m", 50, 1000), ("exposure_ev", -4, 4),
                ("camera_fov", 60, 100), ("rain_particles_per_second", 0, 1000),
                ("leaf_fall_per_second", 0, 100), ("fireflies_per_100m2", 0, 100),
                ("smoke_per_second", 0, 100),
            ):
                value = profile.get(key)
                if isinstance(value, bool) or not isinstance(value, (int, float)) or not math.isfinite(value) or not low <= value <= high:
                    errs.append(f"{path}: {key} must be finite and in [{low}, {high}]")
            for key in ("mist", "water_reflections", "camera_shake"):
                if not isinstance(profile.get(key), bool):
                    errs.append(f"{path}: {key} must be boolean")
            budget = profile.get("budget")
            if not isinstance(budget, dict):
                errs.append(f"{path}: budget must be an object")
            else:
                for key in ("draw_calls", "triangles_visible", "texture_memory_mb"):
                    nonnegative_number(budget, key, path, positive=True)
    if isinstance(visuals.get("region_palettes"), dict):
        for region, palette in visuals["region_palettes"].items():
            if not isinstance(palette, dict) or set(palette) != {"foliage_tint", "water_tint"}:
                errs.append(f"{visual_path}.region_palettes.{region}: expected foliage_tint and water_tint")
                continue
            for key, color in palette.items():
                if not isinstance(color, list) or len(color) != 3 or any(
                    isinstance(c, bool) or not isinstance(c, (int, float)) or not math.isfinite(c) or not 0 <= c <= 1 for c in color
                ):
                    errs.append(f"{visual_path}.region_palettes.{region}.{key}: expected RGB in [0,1]")
    else:
        errs.append(f"{visual_path}: region_palettes must be an object")
    seasons = visuals.get("season_tints")
    if not isinstance(seasons, dict) or set(seasons) != {"wet", "dry"}:
        errs.append(f"{visual_path}: season_tints must define wet and dry")
    else:
        for season, palette in seasons.items():
            if not isinstance(palette, dict) or set(palette) != {"foliage", "water"}:
                errs.append(f"{visual_path}.season_tints.{season}: expected foliage and water")
                continue
            for key, color in palette.items():
                if not isinstance(color, list) or len(color) != 3 or any(
                    isinstance(c, bool) or not isinstance(c, (int, float)) or not math.isfinite(c) or not 0 <= c <= 1 for c in color
                ):
                    errs.append(f"{visual_path}.season_tints.{season}.{key}: expected RGB in [0,1]")
    procedural = visuals.get("procedural")
    if not isinstance(procedural, dict):
        errs.append(f"{visual_path}: procedural must be an object")
    else:
        for key, low, high in (("vegetation_cull_m", 50, 1000), ("max_tree_instances", 1, 2000),
                               ("min_prop_scale", 0.1, 2), ("max_prop_scale", 0.1, 2)):
            value = procedural.get(key)
            if isinstance(value, bool) or not isinstance(value, (int, float)) or not math.isfinite(value) or not low <= value <= high:
                errs.append(f"{visual_path}.procedural: {key} must be finite and in [{low}, {high}]")
        if procedural.get("tree_collision") not in ("none", "simple") or procedural.get("prop_collision") not in ("none", "simple"):
            errs.append(f"{visual_path}.procedural: collision policy must be none or simple")
        if isinstance(procedural.get("min_prop_scale"), (int, float)) and isinstance(procedural.get("max_prop_scale"), (int, float)) and procedural["min_prop_scale"] > procedural["max_prop_scale"]:
            errs.append(f"{visual_path}.procedural: min_prop_scale exceeds max_prop_scale")
    effects = visuals.get("effects")
    if not isinstance(effects, dict) or not isinstance(effects.get("cpu_fallback"), bool):
        errs.append(f"{visual_path}: effects must define a boolean cpu_fallback")
    else:
        for key in ("water_wake_width_m", "rain_splash_radius_m"):
            nonnegative_number(effects, key, visual_path, positive=True)
        for key in ("firefly_night_start_hour", "firefly_night_end_hour"):
            value = effects.get(key)
            if isinstance(value, bool) or not isinstance(value, (int, float)) or not math.isfinite(value) or not 0 <= value < 24:
                errs.append(f"{visual_path}.effects: {key} must be an hour in [0,24)")
    limits = visuals.get("asset_limits")
    if not isinstance(limits, dict):
        errs.append(f"{visual_path}: asset_limits must be an object")
    else:
        for key in ("texture_dimension", "texture_memory_mb", "static_mesh_triangles", "warning_file_mb", "reject_file_mb"):
            nonnegative_number(limits, key, visual_path, positive=True)
        warning_mb = limits.get("warning_file_mb")
        reject_mb = limits.get("reject_file_mb")
        if isinstance(warning_mb, (int, float)) and isinstance(reject_mb, (int, float)) and warning_mb >= reject_mb:
            errs.append(f"{visual_path}: reject_file_mb must exceed warning_file_mb")

if isinstance(visuals, dict) and isinstance(visuals.get("asset_limits"), dict):
    warning_mb = visuals["asset_limits"].get("warning_file_mb", 25)
    reject_mb = visuals["asset_limits"].get("reject_file_mb", 100)
    valid_file_limits = all(
        isinstance(value, (int, float)) and not isinstance(value, bool) and math.isfinite(value) and value > 0
        for value in (warning_mb, reject_mb)
    ) and warning_mb < reject_mb
    if valid_file_limits:
        warning_bytes = warning_mb * 1024 * 1024
        reject_bytes = reject_mb * 1024 * 1024
    else:
        warning_bytes, reject_bytes = float("inf"), float("inf")
    for path in ROOT.rglob("*"):
        if not path.is_file() or ".git" in path.relative_to(ROOT).parts:
            continue
        size = path.stat().st_size
        if size > reject_bytes:
            errs.append(f"{path.relative_to(ROOT)}: file exceeds {reject_bytes // (1024 * 1024)} MB asset limit")
        elif size > warning_bytes:
            print(f"WARNING large file {path.relative_to(ROOT)}: {size // (1024 * 1024)} MB")


species_path = "Content/Data/species.json"
species = records(species_path)
unique_ids(species, species_path)
species_ids = {
    "".join(character for character in item["id"].casefold() if character.isalnum())
    for item in species
    if isinstance(item, dict) and isinstance(item.get("id"), str)
}
habitat_path = "Data/Ecology/fish_habitat.json"
habitat = documents.get(habitat_path)
habitat_profiles = records(habitat_path, "species")
habitat_ids = unique_ids(habitat_profiles, f"{habitat_path}.species")
habitat_fields = (
    ("preferredDepthCm", 0, 5000, False),
    ("depthToleranceCm", 0, 5000, True),
    ("preferredFlowCmPerSec", 0, 1000, False),
    ("flowToleranceCmPerSec", 0, 1000, True),
    ("preferredCanopy01", 0, 1, False),
    ("peakHour", 0, 24, False),
    ("baseWeight", 0, 1000, True),
    ("rainBonus01", 0, 1, False),
)
for index, profile in enumerate(habitat_profiles):
    path = f"{habitat_path}.species[{index}]"
    if not isinstance(profile, dict):
        errs.append(f"{path}: expected object")
        continue
    species_id = profile.get("id")
    normalized_id = "".join(character for character in species_id.casefold() if character.isalnum()) if isinstance(species_id, str) else ""
    if normalized_id not in species_ids:
        errs.append(f"{path}: unknown species {species_id}")
    for field, minimum, maximum, positive in habitat_fields:
        value = nonnegative_number(profile, field, path, positive=positive)
        if value is not None and not minimum <= value <= maximum:
            errs.append(f"{path}: {field} must be in [{minimum}, {maximum}]")

habitat_source = ROOT / "Source/SungaiKalimantan/Ecology/SKHabitatSpawnSubsystem.cpp"
habitat_source_text = habitat_source.read_text(encoding="utf-8")
source_profiles = {}
for match in re.finditer(r'MakeProfile\s*\(\s*TEXT\("([^"]+)"\)\s*,([^)]*)\)', habitat_source_text):
    values = []
    for value in match.group(2).split(","):
        try:
            values.append(float(value.strip().removesuffix("f")))
        except ValueError:
            values = []
            break
    if len(values) == len(habitat_fields):
        source_profiles[match.group(1).casefold()] = values
if len(source_profiles) != len(habitat_ids):
    errs.append(f"{habitat_path}: habitat profile count does not match the C++ fallback")
for profile in habitat_profiles:
    if not isinstance(profile, dict) or not isinstance(profile.get("id"), str):
        continue
    profile_id = profile["id"].casefold()
    source_values = source_profiles.get(profile_id)
    if source_values is None:
        errs.append(f"{habitat_path}: {profile['id']} has no C++ habitat profile")
        continue
    for (field, _, _, _), source_value in zip(habitat_fields, source_values):
        value = profile.get(field)
        if isinstance(value, (int, float)) and not isinstance(value, bool) and not math.isclose(value, source_value, rel_tol=0, abs_tol=1e-6):
            errs.append(f"{habitat_path}: {profile['id']}.{field} differs from the C++ fallback")
biome_path = "Data/Biomes/biome_zones.json"
biomes = documents.get(biome_path)
biome_zones = records(biome_path, "zones")
biome_ids = unique_ids(biome_zones, f"{biome_path}.zones")
if not isinstance(biomes, dict) or biomes.get("seed") != 20261230:
    errs.append(f"{biome_path}: deterministic seed 20261230 is required")
zone_ranges = []
for index, zone in enumerate(biome_zones):
    path = f"{biome_path}.zones[{index}]"
    if not isinstance(zone, dict):
        errs.append(f"{path}: expected object")
        continue
    lower = zone.get("dBankMinM")
    upper = zone.get("dBankMaxM")
    if any(isinstance(value, bool) or not isinstance(value, (int, float)) or not math.isfinite(value) for value in (lower, upper)) or lower >= upper:
        errs.append(f"{path}: dBankMinM and dBankMaxM must be finite and ordered")
    else:
        zone_ranges.append((lower, upper, path))
    if not isinstance(zone.get("surface"), str) or not zone["surface"].strip():
        errs.append(f"{path}: surface must be a non-empty string")
    flora = zone.get("flora")
    if not isinstance(flora, list) or not flora:
        errs.append(f"{path}: flora must be a non-empty array")
    else:
        for flora_index, plant in enumerate(flora):
            plant_path = f"{path}.flora[{flora_index}]"
            if not isinstance(plant, dict):
                errs.append(f"{plant_path}: expected object")
                continue
            for key in ("species", "common"):
                if not isinstance(plant.get(key), str) or not plant[key].strip():
                    errs.append(f"{plant_path}: {key} must be a non-empty string")
            nonnegative_number(plant, "densityPer100m2", plant_path, positive=True)
    tilt = zone.get("phototropismTiltDeg")
    if tilt is not None:
        if not isinstance(tilt, dict):
            errs.append(f"{path}: phototropismTiltDeg must be an object")
        else:
            minimum = nonnegative_number(tilt, "min", path)
            maximum = nonnegative_number(tilt, "max", path)
            if minimum is not None and maximum is not None and (minimum > maximum or maximum > 45):
                errs.append(f"{path}: phototropism tilt must be ordered within [0, 45]")
            if tilt.get("toward") != "river_channel":
                errs.append(f"{path}: phototropism must tilt toward river_channel")
zone_ranges.sort()
for previous, current in zip(zone_ranges, zone_ranges[1:]):
    if not math.isclose(previous[1], current[0], rel_tol=0, abs_tol=1e-6):
        errs.append(f"{biome_path}: bank-distance zones must be contiguous ({previous[2]}, {current[2]})")
for index, item in enumerate(species):
    path = f"{species_path}[{index}]"
    if not isinstance(item, dict):
        errs.append(f"{path}: expected object")
        continue
    if "rare" in item and not isinstance(item["rare"], bool):
        errs.append(f"{path}: rare must be boolean")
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
dialogue_quests = []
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
    waypoints = npc.get("patrol_waypoints_cm")
    if not isinstance(waypoints, list) or not waypoints:
        errs.append(f"{path}: patrol_waypoints_cm must be a non-empty array")
    else:
        for waypoint_index, point in enumerate(waypoints):
            valid_point = isinstance(point, list) and len(point) == 3 and all(
                isinstance(value, (int, float)) and not isinstance(value, bool) and math.isfinite(value)
                for value in point
            )
            if not valid_point:
                errs.append(f"{path}.patrol_waypoints_cm[{waypoint_index}]: expected finite [x,y,z] centimeters")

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
            dialogue_quests.append(quest)
            giver = quest.get("giver")
            if not isinstance(giver, str) or giver.casefold() not in npc_ids:
                errs.append(f"{record_path}: unknown NPC giver {giver}")
            reputation = quest.get("reward_reputation", 1)
            if isinstance(reputation, bool) or not isinstance(reputation, int) or not -100 <= reputation <= 100:
                errs.append(f"{record_path}: reward_reputation must be an integer in [-100, 100]")
            village = quest.get("reputation_village", "KampungLanting")
            if not isinstance(village, str) or not village.strip():
                errs.append(f"{record_path}: reputation_village must be a non-empty string")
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
            dialogue_en = quest.get("dialogue_en")
            if not isinstance(quest.get("title_en"), str) or not quest["title_en"].strip() or not isinstance(dialogue_en, dict):
                errs.append(f"{record_path}: title_en and dialogue_en translations are required")
            elif any(not isinstance(dialogue_en.get(line_key), str) or not dialogue_en[line_key].strip()
                     for line_key in ("offer", "progress", "complete")):
                errs.append(f"{record_path}: dialogue_en offer/progress/complete must be non-empty strings")
            prerequisites = quest.get("prerequisites", [])
            if not isinstance(prerequisites, list) or any(not isinstance(item, str) or not item.strip() for item in prerequisites):
                errs.append(f"{record_path}: prerequisites must contain non-empty ids")
            elif len({item.casefold() for item in prerequisites}) != len(prerequisites) or (isinstance(quest.get("id"), str) and quest["id"].casefold() in {item.casefold() for item in prerequisites}):
                errs.append(f"{record_path}: duplicate or self prerequisite")
            objectives = quest.get("objectives")
            if objectives is not None:
                if not isinstance(objectives, list) or not objectives:
                    errs.append(f"{record_path}: objectives must be a non-empty array")
                else:
                    for objective_index, objective in enumerate(objectives):
                        objective_path = f"{record_path}.objectives[{objective_index}]"
                        if not isinstance(objective, dict):
                            errs.append(f"{objective_path}: expected object")
                            continue
                        objective_species = objective.get("species")
                        normalized_objective_species = "".join(character for character in objective_species.casefold() if character.isalnum()) if isinstance(objective_species, str) else ""
                        if normalized_objective_species not in species_ids:
                            errs.append(f"{objective_path}: unknown species {objective_species}")
                        nonnegative_number(objective, "count", objective_path, positive=True)
                        for field, maximum in (("min_rain_01", 1), ("min_flow_cm_s", 300), ("max_flow_cm_s", 300)):
                            value = objective.get(field)
                            if value is not None and (isinstance(value, bool) or not isinstance(value, (int, float)) or not math.isfinite(value) or value < 0 or value > maximum):
                                errs.append(f"{objective_path}: {field} must be in [0, {maximum}]")
                        minimum_flow = objective.get("min_flow_cm_s", 0)
                        maximum_flow = objective.get("max_flow_cm_s", 300)
                        if isinstance(minimum_flow, (int, float)) and isinstance(maximum_flow, (int, float)) and minimum_flow > maximum_flow:
                            errs.append(f"{objective_path}: min_flow_cm_s exceeds max_flow_cm_s")

dialogue_ids = {item["id"].casefold() for item in dialogue_quests if isinstance(item, dict) and isinstance(item.get("id"), str)}
for quest in dialogue_quests:
    if not isinstance(quest, dict):
        continue
    for prerequisite in quest.get("prerequisites", []) if isinstance(quest.get("prerequisites", []), list) else []:
        if isinstance(prerequisite, str) and prerequisite.casefold() not in dialogue_ids:
            errs.append(f"dialogue quest {quest.get('id')}: unknown prerequisite {prerequisite}")
resolved = set()
while len(resolved) < len(dialogue_ids):
    new_ids = {
        quest["id"].casefold()
        for quest in dialogue_quests
        if isinstance(quest, dict) and isinstance(quest.get("id"), str)
        and quest["id"].casefold() not in resolved
        and isinstance(quest.get("prerequisites", []), list)
        and all(isinstance(item, str) and item.casefold() in resolved for item in quest.get("prerequisites", []))
    }
    if not new_ids:
        if dialogue_ids - resolved:
            errs.append("Content/Data/dialogue_quests.json: prerequisite cycle or invalid prerequisite")
        break
    resolved.update(new_ids)

catalog_path = "Content/Data/market_catalog.json"
catalog = documents.get(catalog_path)
catalog_item_ids = set()
if not isinstance(catalog, dict) or not isinstance(catalog.get("items"), list) or not catalog["items"]:
    errs.append(f"{catalog_path}: items must be a non-empty array")
else:
    catalog_items = catalog["items"]
    catalog_item_ids = unique_ids(catalog_items, catalog_path)
    for index, item in enumerate(catalog_items):
        path = f"{catalog_path}.items[{index}]"
        if not isinstance(item, dict):
            errs.append(f"{path}: expected object")
            continue
        nonnegative_number(item, "price_rupiah", path)
        stock = nonnegative_number(item, "stock", path)
        maximum = nonnegative_number(item, "max_stock", path)
        if stock is not None and maximum is not None and stock > maximum:
            errs.append(f"{path}: stock exceeds max_stock")

branches_path = "Content/Data/world_branches.json"
world = documents.get(branches_path)
branch_ids = set()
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
recipe_output_ids = set()
material_header = ROOT / "Source/SungaiKalimantan/SKTypesStage3.h"
material_match = re.search(r"enum\s+class\s+ESKMaterial\s*:\s*uint8\s*\{([^}]*)\}", material_header.read_text())
material_ids = {
    value.strip().split("=")[0].strip()
    for value in material_match.group(1).split(",")
    if value.strip()
} if material_match else set()
if not material_ids:
    errs.append(f"{material_header.relative_to(ROOT)}: ESKMaterial enum missing")
for index, recipe in enumerate(recipes):
    path = f"{recipes_path}[{index}]"
    if not isinstance(recipe, dict):
        errs.append(f"{path}: expected object")
        continue
    nonnegative_number(recipe, "seconds", path, positive=True)
    nonnegative_number(recipe, "level", path, positive=True)
    if not isinstance(recipe.get("name"), str) or not recipe["name"].strip():
        errs.append(f"{path}: name must be a non-empty string")
    ingredients = recipe.get("ingredients")
    if not isinstance(ingredients, dict) or not ingredients:
        errs.append(f"{path}: ingredients must be a non-empty object")
    else:
        for item, amount in ingredients.items():
            if not isinstance(item, str) or item not in material_ids:
                errs.append(f"{path}: unknown ingredient material {item}")
            if not isinstance(amount, int) or isinstance(amount, bool) or amount <= 0:
                errs.append(f"{path}: ingredient quantities must be positive integers")
    output = recipe.get("output")
    if not isinstance(output, dict) or not isinstance(output.get("item"), str) or not output["item"].strip():
        errs.append(f"{path}: output.item must be a non-empty string")
    elif not isinstance(output.get("count"), int) or isinstance(output.get("count"), bool) or output["count"] <= 0:
        errs.append(f"{path}: output.count must be a positive integer")
    else:
        recipe_output_ids.add(output["item"].casefold())

upgrades_path = "Content/Data/tool_shop_upgrades.json"
upgrades = documents.get(upgrades_path)
if not isinstance(upgrades, dict) or not isinstance(upgrades.get("upgrades"), list):
    errs.append(f"{upgrades_path}: upgrades must be an array")
else:
    items = upgrades["upgrades"]
    unique_ids(items, f"{upgrades_path}.upgrades")
    nonnegative_number(upgrades, "max_level", upgrades_path, positive=True)
    upgrade_ids = {item["id"].casefold() for item in items if isinstance(item, dict) and isinstance(item.get("id"), str)}
    for index, item in enumerate(items):
        path = f"{upgrades_path}.upgrades[{index}]"
        if not isinstance(item, dict):
            errs.append(f"{path}: expected object")
            continue
        nonnegative_number(item, "base_cost", path, positive=True)
        if item.get("prerequisite") is not None and not isinstance(item.get("prerequisite"), str):
            errs.append(f"{path}: prerequisite must be a string or null")
        elif isinstance(item.get("prerequisite"), str) and item["prerequisite"].casefold() not in upgrade_ids:
            errs.append(f"{path}: unknown prerequisite")
        elif isinstance(item.get("prerequisite"), str) and item["prerequisite"].casefold() == str(item.get("id", "")).casefold():
            errs.append(f"{path}: item cannot require itself")
        for effect in ("speed", "current_resistance", "capacity_kg", "durability", "fuel_efficiency", "light"):
            nonnegative_number(item, effect, path)
        capacity = item.get("net_capacity")
        if not isinstance(capacity, int) or isinstance(capacity, bool) or capacity < 0:
            errs.append(f"{path}: net_capacity must be a non-negative integer")

fishing_path = "Content/Data/fishing_spots.json"
fishing = documents.get(fishing_path)
spots = fishing.get("spots") if isinstance(fishing, dict) else None
if not isinstance(spots, list) or not spots:
    errs.append(f"{fishing_path}: spots must be a non-empty array")
else:
    unique_ids(spots, f"{fishing_path}.spots")
    valid_branches = {value.casefold() for value in branch_ids}
    for index, spot in enumerate(spots):
        path = f"{fishing_path}.spots[{index}]"
        if not isinstance(spot, dict):
            errs.append(f"{path}: expected object")
            continue
        if str(spot.get("region", "")).casefold() not in valid_branches:
            errs.append(f"{path}: unknown region")
        spot_species = spot.get("species")
        if not isinstance(spot_species, list) or not spot_species:
            errs.append(f"{path}: species must be a non-empty array")
        else:
            for species_id in spot_species:
                normalized = "".join(character for character in species_id.casefold() if character.isalnum()) if isinstance(species_id, str) else ""
                if normalized not in species_ids:
                    errs.append(f"{path}: unknown species {species_id}")
        for field in ("hours", "rain"):
            bounds = spot.get(field)
            maximum = 24.0 if field == "hours" else 1.0
            if (not isinstance(bounds, list) or len(bounds) != 2 or
                any(isinstance(value, bool) or not isinstance(value, (int, float)) or not math.isfinite(value) for value in bounds) or
                bounds[0] < 0 or bounds[1] > maximum or bounds[0] > bounds[1]):
                errs.append(f"{path}: {field} must be an ordered pair in [0, {maximum}]")
        activity = nonnegative_number(spot, "activity", path, positive=True)
        if activity is not None and activity > 2:
            errs.append(f"{path}: activity must not exceed 2")

conservation_path = "Content/Data/river_conservation.json"
conservation = documents.get(conservation_path)
conservation_regions = conservation.get("regions") if isinstance(conservation, dict) else None
if not isinstance(conservation_regions, list) or not conservation_regions:
    errs.append(f"{conservation_path}: regions must be a non-empty array")
else:
    unique_ids(conservation_regions, f"{conservation_path}.regions")
    for index, region in enumerate(conservation_regions):
        path = f"{conservation_path}.regions[{index}]"
        if not isinstance(region, dict):
            errs.append(f"{path}: expected object")
            continue
        if str(region.get("id", "")).casefold() not in {value.casefold() for value in branch_ids}:
            errs.append(f"{path}: unknown region")
        quality = nonnegative_number(region, "water_quality", path)
        if quality is not None and quality > 100:
            errs.append(f"{path}: water_quality must be in [0, 100]")
        trash = region.get("trash")
        if not isinstance(trash, int) or isinstance(trash, bool) or trash < 0:
            errs.append(f"{path}: trash must be a non-negative integer")
actions = conservation.get("actions") if isinstance(conservation, dict) else None
if not isinstance(actions, list) or not actions:
    errs.append(f"{conservation_path}: actions must be a non-empty array")
else:
    unique_ids(actions, f"{conservation_path}.actions")
    for index, action in enumerate(actions):
        path = f"{conservation_path}.actions[{index}]"
        if not isinstance(action, dict):
            errs.append(f"{path}: expected object")
            continue
        for field in ("cost", "quality_gain", "reputation"):
            nonnegative_number(action, field, path)
        cost = action.get("cost", 0)
        if isinstance(cost, (int, float)) and not isinstance(cost, bool) and cost > 0 and (
            not isinstance(action.get("item"), str) or not action["item"].strip()
        ):
            errs.append(f"{path}: item required when cost is positive")
        elif isinstance(action.get("item"), str) and action["item"].casefold() not in recipe_output_ids | catalog_item_ids:
            errs.append(f"{path}: item must be craftable or available in the market")
quality_effects = conservation.get("quality_effects") if isinstance(conservation, dict) else None
if not isinstance(quality_effects, dict):
    errs.append(f"{conservation_path}: quality_effects must be an object")
else:
    activity_min = nonnegative_number(quality_effects, "fish_activity_min", conservation_path)
    activity_max = nonnegative_number(quality_effects, "fish_activity_max", conservation_path)
    price_bonus = nonnegative_number(quality_effects, "price_bonus_max", conservation_path)
    if activity_min is not None and activity_max is not None and (activity_min > activity_max or activity_max > 2):
        errs.append(f"{conservation_path}: fish activity range must be ordered within [0, 2]")
    if price_bonus is not None and price_bonus > 1:
        errs.append(f"{conservation_path}: price_bonus_max must be in [0, 1]")

needs_path = "Content/Data/player_needs.json"
needs = documents.get(needs_path)
if not isinstance(needs, dict) or not isinstance(needs.get("enabled"), bool):
    errs.append(f"{needs_path}: enabled must be boolean")
else:
    for field in ("hunger_loss_per_minute", "stamina_regen_per_minute_resting",
                  "stamina_loss_per_minute_swimming", "meal_hunger_restore",
                  "meal_stamina_restore", "dock_rest_stamina_per_minute",
                  "minimum_hunger_for_activity"):
        nonnegative_number(needs, field, needs_path)

story_path = "Content/Data/story_world.json"
story = documents.get(story_path)
story_nodes = story.get("nodes") if isinstance(story, dict) else None
story_events = story.get("events") if isinstance(story, dict) else None
story_endings = story.get("endings") if isinstance(story, dict) else None
story_node_ids = set()
story_choice_ids = set()
story_flags = set()
story_journal_ids = set()
story_memory_ids = set()
story_edges = {}
if not isinstance(story, dict) or story.get("schema_version") != 1:
    errs.append(f"{story_path}: schema_version 1 and an object are required")
if not isinstance(story_nodes, list) or not story_nodes:
    errs.append(f"{story_path}: nodes must be a non-empty array")
    story_nodes = []
else:
    story_node_ids = unique_ids(story_nodes, f"{story_path}.nodes")
    story_node_by_id = {
        node["id"].casefold(): node for node in story_nodes
        if isinstance(node, dict) and isinstance(node.get("id"), str)
    }
    chapter_ids = set()
    terminal_nodes = set()
    for index, node in enumerate(story_nodes):
        path = f"{story_path}.nodes[{index}]"
        if not isinstance(node, dict):
            errs.append(f"{path}: expected object")
            continue
        chapter = node.get("chapter")
        if not isinstance(chapter, int) or isinstance(chapter, bool) or chapter not in (1, 2, 3):
            errs.append(f"{path}: chapter must be 1, 2, or 3")
        else:
            chapter_ids.add(chapter)
        for key in ("text_id", "journal_id", "memory_id"):
            value = node.get(key)
            if not isinstance(value, str) or not value.strip():
                errs.append(f"{path}: {key} must be a non-empty localization ID")
            elif isinstance(localization, dict) and value not in localization.get("id", {}):
                errs.append(f"{path}: {key} {value} has no ID/EN localization")
        journal_id = node.get("journal_id")
        memory_id = node.get("memory_id")
        if isinstance(journal_id, str):
            story_journal_ids.add(journal_id.casefold())
        if isinstance(memory_id, str):
            story_memory_ids.add(memory_id.casefold())
        terminal = node.get("terminal")
        choices = node.get("choices")
        if not isinstance(terminal, bool) or not isinstance(choices, list):
            errs.append(f"{path}: terminal must be boolean and choices an array")
            continue
        if terminal:
            terminal_nodes.add(node["id"].casefold())
            if choices:
                errs.append(f"{path}: terminal nodes cannot have choices")
        elif not choices:
            errs.append(f"{path}: non-terminal nodes require choices")
        story_edges[node["id"].casefold()] = []
        for choice_index, choice in enumerate(choices):
            choice_path = f"{path}.choices[{choice_index}]"
            if not isinstance(choice, dict):
                errs.append(f"{choice_path}: expected object")
                continue
            choice_id = choice.get("id")
            if not isinstance(choice_id, str) or not choice_id.strip():
                errs.append(f"{choice_path}: id must be a non-empty stable ID")
            elif choice_id.casefold() in story_choice_ids:
                errs.append(f"{story_path}: duplicate choice id {choice_id}")
            else:
                story_choice_ids.add(choice_id.casefold())
            text_id = choice.get("text_id")
            if not isinstance(text_id, str) or not text_id.strip() or (
                isinstance(localization, dict) and text_id not in localization.get("id", {})
            ):
                errs.append(f"{choice_path}: text_id must reference an ID/EN localization")
            next_node = choice.get("next_node")
            if not isinstance(next_node, str) or not next_node.strip():
                errs.append(f"{choice_path}: next_node is required to prevent a story softlock")
            else:
                next_key = next_node.casefold()
                story_edges[node["id"].casefold()].append(next_key)
                target = story_node_by_id.get(next_key)
                if target is None:
                    errs.append(f"{choice_path}: unknown next_node {next_node}")
                elif isinstance(chapter, int) and not isinstance(chapter, bool) and isinstance(target.get("chapter"), int) and (
                    target["chapter"] < chapter or target["chapter"] > chapter + 1
                ):
                    errs.append(f"{choice_path}: story links must stay in the chapter or advance by one")
            flag = choice.get("flag")
            if flag is not None:
                if not isinstance(flag, str) or not flag.strip():
                    errs.append(f"{choice_path}: flag must be a non-empty stable ID")
                else:
                    story_flags.add(flag.casefold())
            for key, minimum, maximum in (
                ("reputation_delta", -100, 100), ("conservation_delta", -100, 100),
                ("economy_delta", -100, 100), ("money_delta", -1000000, 1000000),
            ):
                value = choice.get(key, 0)
                if not isinstance(value, int) or isinstance(value, bool) or not minimum <= value <= maximum:
                    errs.append(f"{choice_path}: {key} must be an integer in [{minimum}, {maximum}]")
    if chapter_ids != {1, 2, 3}:
        errs.append(f"{story_path}: story must include all three chapters")
    start_node = story.get("start_node") if isinstance(story, dict) else None
    if not isinstance(start_node, str) or start_node.casefold() not in story_node_ids:
        errs.append(f"{story_path}: start_node must reference a known node")
    elif story_node_by_id.get(start_node.casefold(), {}).get("chapter") != 1:
        errs.append(f"{story_path}: start_node must be in chapter 1")
    else:
        visiting = set()
        resolved = set()

        def visit_story_node(node_id):
            if node_id in visiting:
                errs.append(f"{story_path}: story graph contains a cycle at {node_id}")
                return
            if node_id in resolved:
                return
            visiting.add(node_id)
            for next_id in story_edges.get(node_id, []):
                if next_id in story_node_ids:
                    visit_story_node(next_id)
            visiting.remove(node_id)
            resolved.add(node_id)

        visit_story_node(start_node.casefold())
        if resolved != story_node_ids:
            errs.append(f"{story_path}: every story node must be reachable from start_node")
        if not (resolved & terminal_nodes):
            errs.append(f"{story_path}: at least one reachable terminal node is required")

if not isinstance(story_events, list):
    errs.append(f"{story_path}: events must be an array")
else:
    unique_ids(story_events, f"{story_path}.events")
    valid_regions = {value.casefold() for value in branch_ids}
    for index, event in enumerate(story_events):
        path = f"{story_path}.events[{index}]"
        if not isinstance(event, dict):
            errs.append(f"{path}: expected object")
            continue
        if not isinstance(event.get("region"), str) or event["region"].casefold() not in valid_regions:
            errs.append(f"{path}: region must reference a known river branch")
        for key in ("title_id", "description_id", "journal_id", "memory_id"):
            value = event.get(key)
            if not isinstance(value, str) or not value.strip() or (
                isinstance(localization, dict) and value not in localization.get("id", {})
            ):
                errs.append(f"{path}: {key} must reference an ID/EN localization")
        for key, minimum, maximum in (
            ("first_day", 1, 2147483647), ("repeat_days", 1, 3650),
            ("start_minute", 0, 1439), ("duration_minutes", 1, 1440),
            ("minimum_conservation", -100, 1000),
        ):
            default = 0 if key == "minimum_conservation" else None
            value = event.get(key, default)
            if value is None or not isinstance(value, int) or isinstance(value, bool) or not minimum <= value <= maximum:
                errs.append(f"{path}: {key} must be an integer in [{minimum}, {maximum}]")
        start_minute, duration = event.get("start_minute"), event.get("duration_minutes")
        if isinstance(start_minute, int) and isinstance(duration, int) and start_minute + duration > 1440:
            errs.append(f"{path}: scheduled event window must remain within one day")
        rain = event.get("minimum_rain_01", 0)
        if isinstance(rain, bool) or not isinstance(rain, (int, float)) or not math.isfinite(rain) or not 0 <= rain <= 1:
            errs.append(f"{path}: minimum_rain_01 must be in [0, 1]")
        required_flag = event.get("required_flag")
        if required_flag is not None and (
            not isinstance(required_flag, str) or required_flag.casefold() not in story_flags
        ):
            errs.append(f"{path}: required_flag must be set by a story choice")

if not isinstance(story_endings, list) or len(story_endings) < 3:
    errs.append(f"{story_path}: at least three branching endings are required")
else:
    ending_ids = unique_ids(story_endings, f"{story_path}.endings")
    fallback_count = 0
    priorities = set()
    for index, ending in enumerate(story_endings):
        path = f"{story_path}.endings[{index}]"
        if not isinstance(ending, dict):
            errs.append(f"{path}: expected object")
            continue
        for key in ("title_id", "epilogue_id", "journal_id"):
            value = ending.get(key)
            if not isinstance(value, str) or not value.strip() or (
                isinstance(localization, dict) and value not in localization.get("id", {})
            ):
                errs.append(f"{path}: {key} must reference an ID/EN localization")
        for key, minimum, maximum in (
            ("minimum_quests", 0, 2147483647), ("minimum_reputation", -100, 100),
            ("minimum_conservation", -100, 1000), ("minimum_economy", -100, 100),
            ("priority", -100000, 100000),
        ):
            value = ending.get(key, 0)
            if not isinstance(value, int) or isinstance(value, bool) or not minimum <= value <= maximum:
                errs.append(f"{path}: {key} must be an integer in [{minimum}, {maximum}]")
        if ending.get("fallback") is True:
            fallback_count += 1
        elif not isinstance(ending.get("fallback"), bool):
            errs.append(f"{path}: fallback must be boolean")
        priority = ending.get("priority")
        if isinstance(priority, int) and not isinstance(priority, bool):
            if priority in priorities:
                errs.append(f"{story_path}: ending priorities must be unique for deterministic selection")
            priorities.add(priority)
    if fallback_count != 1:
        errs.append(f"{story_path}: exactly one fallback ending is required to avoid a softlock")

print("ERROR:", errs if errs else "tidak ada")
sys.exit(1 if errs else 0)
