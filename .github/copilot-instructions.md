# Sungai Kalimantan — Unreal Engine 5.4 Engineering Contract

## Vision & Hard Constraints
- Hyper-realistic open-world Borneo peatland river exploration & fishing
  simulation for Android. Gameplay: mancing, menjala, bubu (udang galah,
  ikan sungai, kepiting bakau).
- STRICTLY NO stylized/cartoon rendering, NO tropical Caribbean bright-blue
  water. River water is amber/brown blackwater (peat tannin).
- Performance: scalable, TSR + Software Lumen baseline; Android mid-range
  target. Dev laptop is Windows Lenovo, exact GPU/RAM/SSD unknown — do not
  assume Nanite/Lumen budgets until specs are provided.

## Architecture Rules (Code-First, ADR-0001)
- ALL simulation math (buoyancy, river flow, ecological spawning, fishing
  line physics, bioacoustics) lives in C++ (`Source/SungaiKalimantan/`),
  HLSL (`Shaders/`), Python (`Scripts/Editor/`), or JSON (`Data/`).
- Blueprints are thin wiring wrappers only (assets, anims, materials, HUD).
- Never modify binary files (`Content/**/*.uasset`, `Content/**/*.umap`)
  from code tasks. Binaries go through Git LFS (see `.gitattributes`).
- Mark `UObject*` members with `UPROPERTY()` / `TObjectPtr<T>`.
- No dynamic allocations or heavy actor scans inside `Tick()`; use
  subsystems, fixed-timestep sub-stepping, spatial queries.
- Prefix classes `SK`. Check for duplicate types/classes before adding
  (past bug: duplicate `ESKWeather` enum broke the build).
- One task, one branch, one small PR. Do not upload ZIPs to the repo.

## Realism Invariants
- Water optics: Beer-Lambert peat absorption (`Shaders/PeatWater.ush`).
- Single source of river truth: `USKRiverFlowFieldSubsystem`
  (flow, depth, signed `d_bank`). Do not recompute river geometry elsewhere.
- Bank flora zoning by signed distance to bank + phototropism tilt toward
  the channel (`Data/Biomes/biome_zones.json`, seed 20261230).
- Fish spawns query habitat suitability (`USKHabitatSpawnSubsystem`),
  never flat RNG. Data: `Data/Ecology/fish_habitat.json`.
- Audio layers driven by `USKBioacousticParameterDriver` parameters.

## Coding Style & Validation
- `UE_LOG(LogSungai, ...)`; const correctness; document units
  (cm/s/kg in UE space, SI inside physics formulas, convert at boundaries).
- Every new physics/ecology function ships a deterministic automation test
  in `Source/SungaiKalimantan/Tests/`.
- Validate before claiming done: `python3 Tools/validate_project.py` and
  `python3 Scripts/Editor/validate_data.py` and
  `python3 Tools/validate_agent_config.py`. Never claim a build/APK
  succeeded without a real build log.
- Read `AGENTS.md` and `Docs/ADR/` before changing architecture.

## Tahap 16 — agent dahulu, Unreal kemudian
- Follow `.github/muse-instructions.md`: validate the OmniRoute custom agent
  repository setup first, then verify the UE 5.5 Development Editor build with
  a real log, then the playable loop, and only afterward Android packaging.
- OmniRoute is a repository custom-agent profile, not a built-in Copilot model
  or external provider. Do not invent endpoints or credentials.
- Keep save checksums/migrations, data-driven stable IDs, ID/EN localization,
  mobile budgets, and the no-binary/no-ZIP policy intact.
