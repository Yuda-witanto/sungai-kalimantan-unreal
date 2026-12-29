# Panduan untuk AI (Claude, Muse, Copilot)

Baca README.md (brief), lalu file ini.

## Proyek
Game Android, Unreal Engine 5.4, C++. Mancing, menjala, dan bubu di sungai Kalimantan.

## Kondisi sekarang
- Belum pernah di-build. Belum ada map .umap, Blueprint, mesh final, maupun suara. Tahap 4 sudah ada: SKProceduralWorldBuilder (dunia prosedural placeholder ISM) + SKHUDWidget (HUD C++) di-spawn SKGameMode::BeginPlay — jangan hapus saat merge.
- Logika yang sudah berisi: SKFishingComponent, SKBubuTrap, SKInventoryComponent, SKPlayerCharacter, SKDayWeatherManager.
- Masih kerangka (hanya ActivateSystem): SKAudioManager, SKBoatPawn, SKBubuComponent, SKFaunaAI, SKFishingRodComponent, SKNetComponent, SKQuestComponent, SKSaveGame, SKTideWeatherManager.

## Prioritas
1. Build Development Editor tanpa error.
2. Map uji sederhana, input, dan HUD: satu siklus mancing bisa dimainkan.
3. APK pertama jalan di HP.
4. Baru tambah aset realistis dan fitur lain.

## Aturan
- Jangan klaim berhasil build tanpa log.
- Satu tugas, satu branch, satu PR kecil. Jangan unggah ZIP.
- Prefix kelas SK. Cek dulu agar tidak membuat tipe atau kelas ganda.
- Jangan menambah sistem baru sebelum prioritas 1-3 selesai.

## Tahap 6 — arsitektur Gemini (Code-First)
- ADR di `Docs/ADR/0001..0005` wajib dibaca sebelum ubah arsitektur.
- Sumber kebenaran sungai tunggal: `USKRiverFlowFieldSubsystem`
  (Hydro/); buoyancy `USKKlotokBuoyancyComponent`; ekologi
  `USKHabitatSpawnSubsystem` (Ecology/); senar `USKLineTensionComponent`
  (Fishing/); audio `USKBioacousticParameterDriver` (Audio/).
- Data di `Data/Biomes|Ecology/`, skrip editor `Scripts/Editor/`,
  shader air gambut `Shaders/PeatWater.ush`. Blueprint hanya thin wiring.
- Repo `Yuda-witanto`, Copilot Student di `yudawitan-peluang` (cek
  collaborator). Codespaces penuh s.d. reset 1 Jan 2027, bukan untuk
  Unreal Editor. Laptop dev Windows Lenovo, spek belum diketahui.
- Fungsi fisika/ekologi baru wajib automation test di `Tests/`.

## Tahap 7 — siklus playable
- `Fishing/SKFishingSessionComponent` orkestrasi cast/drift/bite/fight/catch/jual.
- Jala `SKNetComponent`, bubu `SKBubuComponent` wajib sampel flow field.
- Switching `SKPlayerController::ToggleBoat`, save `SKSaveManagerComponent` v7,
  UI `SKInventoryMarketWidget`. Jangan hapus saat merge.

## Tahap 8
- `Assets/SKProceduralMeshFactory`, `Animation/SKAnimStateComponent`, `Narrative/SKDialogueQuestComponent`, `System/SKTutorialComponent|SKAndroidGraphicsSettings|SKProfilingBudgetComponent` terpasang di SKPlayerCharacter. Jangan hapus saat merge.
- PR Copilot #1 merged di repo, tetapi belum tersinkron ke lokal v8; selaraskan sebelum klaim identik.

## Tahap 9
World/Ecology/Economy/System tahap 9 jangan dihapus saat merge. Save wajib checksum SKSaveIntegrityComponent.
