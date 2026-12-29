# Tahap 4 — Dunia prosedural runtime + HUD C++

- `SKProceduralWorldBuilder`: sungai mengikuti `world_layout.json`, tepian,
  dermaga, 8 rumah lanting, ±900 pohon/bakau, klotok & penanda spot
  bubu/jala — semua InstancedStaticMesh (1 draw call/grup), seed
  deterministik 20261230, cull vegetasi 120 m untuk Android.
  Geometri basic-shapes = PLACEHOLDER; ganti mesh ISM dengan aset PBR
  final di editor, layout & gameplay tidak berubah.
- `IsPointInRiver()` untuk validasi mancing/jala/bubu.
- `SKHUDWidget`: HUD UMG C++ (jam/cuaca, uang, stamina, prompt) tanpa
  aset Blueprint; `SKGameMode::BeginPlay` men-spawn builder + HUD.
- `Tools/validate_project.py`: validasi JSON & struktur tanpa Unreal.

Belum terverifikasi: compile Unreal & build APK (tidak ada UE/SDK di
lingkungan ini). Berikutnya: material air/vegetasi final, audio lapangan,
profiling di OPPO Reno6.
