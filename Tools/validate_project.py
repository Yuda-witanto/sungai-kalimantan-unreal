#!/usr/bin/env python3
"""Validasi paket tanpa Unreal: JSON (Content/Data + Data), pasangan
.h/.cpp rekursif, enum ganda, kurung seimbang, uproject UE5.4."""
import json, pathlib, re, sys
root = pathlib.Path(__file__).resolve().parent.parent
errs = []
for base in (root/"Content/Data", root/"Data"):
    for f in sorted(base.rglob("*.json")):
        try: json.loads(f.read_text()); print("JSON OK", f.relative_to(root))
        except Exception as e: errs.append(f"{f.relative_to(root)}: {e}")
src = root/"Source/SungaiKalimantan"
cpps = sorted(src.rglob("*.cpp")); headers = sorted(src.rglob("*.h"))
for cpp in cpps:
    if cpp.name != "SungaiKalimantan.cpp" and not cpp.with_suffix(".h").exists():
        # File test automation tidak punya header pasangan.
        if "Tests" not in cpp.parts:
            errs.append(f"tanpa header: {cpp.relative_to(root)}")
print("CPP:", len(cpps), "H:", len(headers))
enums = {}
for h in headers:
    for m in re.finditer(r"enum\s+class\s+(E\w+)", h.read_text()):
        if m.group(1) in enums:
            errs.append(f"enum ganda {m.group(1)}: {enums[m.group(1)]} & {h.name}")
        enums[m.group(1)] = h.name
for f in cpps + headers:
    t = f.read_text()
    if t.count("{") != t.count("}"):
        errs.append(f"kurung tak seimbang: {f.relative_to(root)}")
up = json.loads((root/"SungaiKalimantan.uproject").read_text())
print("EngineAssociation:", up.get("EngineAssociation"))
if up.get("EngineAssociation") != "5.4":
    errs.append("EngineAssociation bukan 5.4")
for rel in ["Source/SungaiKalimantan/Hydro/SKRiverFlowFieldSubsystem.cpp",
            "Source/SungaiKalimantan/Hydro/SKKlotokBuoyancyComponent.cpp",
            "Source/SungaiKalimantan/Ecology/SKHabitatSpawnSubsystem.cpp",
            "Source/SungaiKalimantan/Fishing/SKLineTensionComponent.cpp",
            "Source/SungaiKalimantan/Audio/SKBioacousticParameterDriver.cpp",
            "Shaders/PeatWater.ush", "Docs/ADR/0001-code-first-orkestrasi-ai.md",
            "Source/SungaiKalimantan/Fishing/SKFishingSessionComponent.cpp",
            "Source/SungaiKalimantan/SKPlayerController.cpp",
            "Source/SungaiKalimantan/SKSaveManagerComponent.cpp",
            "Source/SungaiKalimantan/SKInventoryMarketWidget.cpp",
            "Docs/TAHAP7_SIKLUS_MANCING_PLAYABLE.md",
            "Source/SungaiKalimantan/Assets/SKProceduralMeshFactory.cpp",
            "Source/SungaiKalimantan/Animation/SKAnimStateComponent.cpp",
            "Source/SungaiKalimantan/Narrative/SKDialogueQuestComponent.cpp",
            "Source/SungaiKalimantan/System/SKTutorialComponent.cpp",
            "Source/SungaiKalimantan/System/SKAndroidGraphicsSettings.cpp",
            "Source/SungaiKalimantan/System/SKProfilingBudgetComponent.cpp",
            "Docs/TAHAP8_ASET_ANIMASI_NPC_TUTORIAL_ANDROID.md",
            "Source/SungaiKalimantan/World/SKWorldExpansionComponent.cpp",
            "Source/SungaiKalimantan/Ecology/SKFaunaEcosystemComponent.cpp",
            "Source/SungaiKalimantan/System/SKSaveIntegrityComponent.cpp",
            "Source/SungaiKalimantan/System/SKRuntimeDataSubsystem.cpp",
            "Source/SungaiKalimantan/Ecology/SKRiverConservationComponent.cpp",
            "Source/SungaiKalimantan/Ecology/SKRiverConservationComponent.h",
            "Source/SungaiKalimantan/Tests/SKStage15Tests.cpp",
            "Source/SungaiKalimantan/Narrative/SKStoryWorldComponent.cpp",
            "Source/SungaiKalimantan/Narrative/SKStoryWorldComponent.h",
            "Source/SungaiKalimantan/Tests/SKStage18Tests.cpp",
            "Content/Data/story_world.json",
            "Docs/TAHAP18_CERITA_EVENT_ENDING.md",
            "Docs/TAHAP9_DUNIA_BESAR.md",
            "Docs/TAHAP10_STABILISASI_GAMEPLAY_SAVE_TEST.md",
            "Docs/TAHAP12_RUNTIME_DATA_PATROL_QUEST_MARKET.md",
            "Docs/TAHAP15_MEMANCING_CRAFTING_KONSERVASI.md"]:
    if not (root/rel).exists(): errs.append(f"hilang: {rel}")
for rel in ["Source/SungaiKalimantan/SKHUDWidget.cpp",
            "Source/SungaiKalimantan/SKMinimapComponent.cpp",
            "Source/SungaiKalimantan/SKAudioManager.cpp",
            "Source/SungaiKalimantan/System/SKLocalizationAccessibilityComponent.cpp",
            "Source/SungaiKalimantan/System/SKPhotoEncyclopediaAchievementComponent.cpp",
            "Source/SungaiKalimantan/Tests/SKStage13Tests.cpp",
            "Source/SungaiKalimantan/Tests/SKStage14Tests.cpp",
            "Content/Data/localization_id_en.json",
            "Content/Data/accessibility.json",
            "Content/Data/audio_events.json",
            "Content/Data/visual_profiles.json",
            "Docs/TAHAP14_VISUAL_MASTERPIECE_ANDROID.md",
            "Content/Data/encyclopedia_achievements.json",
            "Content/Data/minimap_markers.json",
            "Content/Data/tutorial.json",
            "Content/Data/fishing_spots.json",
            "Content/Data/river_conservation.json",
            "Content/Data/player_needs.json",
            "Docs/TAHAP13_HUD_AUDIO_LOKALISASI_AKSESIBILITAS.md"]:
    if not (root/rel).exists(): errs.append(f"hilang: {rel}")
game_ini = (root/"Config/DefaultGame.ini").read_text()
if '[/Script/UnrealEd.ProjectPackagingSettings]' not in game_ini or 'DirectoriesToAlwaysStageAsUFS=(Path="Data")' not in game_ini:
    errs.append("Config/DefaultGame.ini: runtime Content/Data not staged as UFS")
engine_ini = (root/"Config/DefaultEngine.ini").read_text()
if '[/Script/Engine.UserInterfaceSettings]' not in engine_ini or 'DPIScaleRule=ShortestSide' not in engine_ini:
    errs.append("Config/DefaultEngine.ini: shortest-side DPI scaling is not enabled")
print("ERROR:", errs if errs else "tidak ada")
import subprocess; _a=subprocess.run([sys.executable,str(root/'Tools/validate_audit.py')]).returncode; sys.exit(1 if errs or _a else 0)
