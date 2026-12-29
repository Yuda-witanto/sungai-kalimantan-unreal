# Panduan untuk AI (Claude, Muse, Copilot)

Baca README.md (brief), lalu file ini.

## Proyek
Game Android, Unreal Engine 5.4, C++. Mancing, menjala, dan bubu di sungai Kalimantan.

## Kondisi sekarang
- Belum pernah di-build. Belum ada map .umap, Blueprint, mesh final, maupun suara. Tahap 4 sudah ada: SKProceduralWorldBuilder (dunia prosedural placeholder ISM) + SKHUDWidget (HUD C++) di-spawn SKGameMode::BeginPlay — jangan hapus saat merge.
- Logika yang sudah berisi: SKFishingComponent, SKBubuTrap, SKInventoryComponent, SKPlayerCharacter, SKDayWeatherManager.
- Masih kerangka (hanya ActivateSystem): SKAudioManager, SKBoatPawn, SKBubuComponent, SKFaunaAI, SKFishingRodComponent, SKNetComponent, SKQuestComponent, SKSaveGame, SKTideWeatherManager.

## Prioritas
1. Selesaikan dan validasi custom agent repo OmniRoute (Tahap 16).
2. Build Development Editor UE 5.5 tanpa error dengan log nyata; jangan ubah
   asosiasi UE 5.4 saat ini secara diam-diam.
3. Map uji sederhana, input, dan HUD: satu siklus mancing bisa dimainkan.
4. APK pertama jalan di HP.
5. Baru tambah aset realistis dan fitur lain.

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

## Tahap 16 — OmniRoute sebelum Unreal build
- Profil custom agent resmi repo ada di `.github/agents/omniroute.agent.md`; ini bukan model/provider eksternal dan tidak memerlukan endpoint atau secret.
- Baca `.github/muse-instructions.md` untuk kontrak fase, data/save, localization IDs, performa Android, dan PR aman.
- Jalankan `python3 Tools/validate_project.py`, `python3 Scripts/Editor/validate_data.py`, dan `python3 Tools/validate_agent_config.py`.
- Setelah konfigurasi agent valid, lanjutkan build UE 5.5 dengan bukti log. Jangan mengklaim compile/APK tanpa benar-benar menjalankannya.


## Aturan tim agen (Koordinator)
- Baca `README.md` lalu `AGENTS.md` sebelum bekerja; laporkan temuan yang bertentangan, jangan diam-diam mengubahnya.
- Satu issue = satu agen = satu branch = satu PR kecil. Maksimal 2 agen/PR paralel; koordinator menugaskan dan mencegah file yang sama disentuh bersamaan.
- Dilarang commit langsung ke `main`. Semua perubahan lewat branch + PR, checks hijau, lalu merge aman.
- Dilarang ZIP/arsip/biner/APK/asset besar baru. ZIP lama `sungai-kalimantan-unreal-v10.zip` (294 KB, Tahap 10) hanya dihapus lewat issue tersendiri setelah isinya dipastikan sudah ada sebagai file sumber.
- Dilarang API key/token/secret di repo, issue, PR, log, atau aplikasi. OmniRoute/agy dipanggil server-side lewat dashboard/relay HTTPS; kunci tidak ditampilkan.
- Dilarang klaim build/compile/APK berhasil tanpa log nyata yang dilampirkan/ditautkan. Tulis batasan dengan jujur.
- Target langkah 1 berikutnya: UE 5.6 + Android SDK 36 — audit dulu (`.uproject`, workflow, `Config/Android`), jangan ubah asosiasi engine diam-diam.
- PR wajib: ringkasan, file diubah, cara verifikasi, risiko, dan checklist tanpa ZIP/secret/klaim build.
