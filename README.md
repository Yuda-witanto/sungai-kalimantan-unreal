# Sungai Kalimantan — Paket Proyek Unreal Engine (Android)

Open world sungai & hutan hujan Kalimantan: **mancing, menjala, memasang bubu**
untuk ikan jelawat/baung/patin, udang galah, dan kepiting bakau. Siklus waktu,
cuaca, inventaris, target harian, dan jual hasil di dermaga.

## Status jujur

Paket ini adalah **proyek Unreal siap dibuka & dikembangkan** (C++ gameplay,
struktur folder, data spesies, layout dunia, dokumen aset & Blueprint).
**APK belum dibuild**: lingkungan pembuat paket ini tidak memiliki Unreal
Engine, Android SDK/NDK, maupun JDK, sehingga build APK harus dilakukan di
komputer dengan Unreal Engine 5.4 terpasang mengikuti `Docs/BUILD_ANDROID.md`.
Peta `.umap`, mesh, material, dan audio final dibuat/diimpor di editor
mengikuti `Docs/WORLD.md` dan `Docs/ASSETS.md` — bukan aset jadi.

## Audit compile Unreal (2026-12-29)

Audit statis mencakup `SungaiKalimantan.uproject`, `Config/*.ini`, target
Game/Editor, `SungaiKalimantan.Build.cs`, serta seluruh source C++. Nama
module/target konsisten, EnhancedInput dan module plugin yang dipakai terdaftar,
dan nama generated header cocok dengan header refleksi. Audit tidak menemukan
error compile yang pasti, tetapi ini **bukan bukti compile Unreal berhasil**.

Validasi yang benar-benar dijalankan dari root repo:

```sh
python3 Tools/validate_project.py
python3 Scripts/Editor/validate_data.py
```

Keduanya selesai tanpa error. Validasi tersebut memeriksa struktur/JSON, bukan
compile C++. UnrealBuildTool dan UnrealEditor tidak tersedia di lingkungan
audit ini, sehingga target Editor tidak dapat di-compile. Workflow CI
`.github/workflows/unreal-ci.yml` juga hanya memvalidasi JSON, enum, dan file
proyek; workflow itu tidak menjalankan UnrealBuildTool.

Untuk verifikasi pada Windows dengan Unreal Engine 5.5, asosiasi proyek saat
ini masih `5.4`; buka proyek dengan UE 5.5 dan konfirmasi/migrasikan asosiasi
versi secara sengaja terlebih dahulu. Setelah itu jalankan dari Developer
Command Prompt (ganti `<UE_5.5>` dan `<repo>` dengan lokasi instalasi dan repo):

```bat
"<UE_5.5>\Engine\Build\BatchFiles\Build.bat" SungaiKalimantanEditor Win64 Development "<repo>\SungaiKalimantan.uproject" -WaitMutex
```

Simpan log UBT dan perbaiki error yang dilaporkan sebelum menyatakan compile
berhasil. Peta `/Game/Maps/L_SungaiKalimantan` dan Blueprint yang dirujuk
dokumentasi belum ada sebagai asset; buat di Unreal Editor sesuai `Docs/WORLD.md`
dan `Docs/BLUEPRINTS.md`. Ketiadaan asset ini masih perlu diverifikasi saat
menguji startup/play, terpisah dari compile C++.

## Isi paket

- `SungaiKalimantan.uproject` — proyek UE 5.4 (plugin: EnhancedInput, Water, Niagara, PCG)
- `Source/SungaiKalimantan/` — C++: karakter pemain, komponen mancing/jala/bubu,
  inventaris, manajer waktu-cuaca, actor bubu, tipe data spesies
- `Content/Data/` — `species.json` (14 spesies Kalimantan), `world_layout.json`
- `Docs/BUILD_ANDROID.md` — langkah build APK/AAB + Windows
- `Docs/WORLD.md` — membangun peta: landscape, sungai, hutan, kampung lanting
- `Docs/BLUEPRINTS.md` — Blueprint yang perlu dibuat di atas kelas C++
- `Docs/ASSETS.md` — daftar aset flora/fauna/suara yang dibutuhkan + sumbernya
- `Docs/GAMEPLAY.md` — aturan main & ekonomi

## Mulai cepat

1. Pasang Unreal Engine 5.4 + Visual Studio 2022 (workload Game development with C++).
2. Klik kanan `SungaiKalimantan.uproject` → Generate Visual Studio project files → build.
3. Buka proyek, buat peta & Blueprint mengikuti Docs, tekan Play.
4. Build Android mengikuti `Docs/BUILD_ANDROID.md`.

## Pengembangan lanjutan
Fauna AI, perahu klotok, audio manager, quest desa, cuaca-pasang, komponen pancing/jala/bubu terpisah, ekonomi pasar, save game, data flora/fauna/quest, roadmap Android, CI validasi. APK belum dibuild.

## Tahap 3
Karakter/stamina/progresi, UI sentuh, minimap, NPC desa, pasar, crafting alat, data tangkapan detail 14 spesies, material/air/vegetasi spec, audio events. Lihat Docs/TAHAP3_KARAKTER_UI_NPC_PASAR.md. APK belum dibuild.

## Tahap 4
Dunia prosedural runtime (sungai/dermaga/rumah lanting/bakau/klotok placeholder ISM) + HUD C++ + validator. Lihat Docs/TAHAP4_DUNIA_PROSEDURAL_HUD.md. APK belum dibuild.


## Tahap 5 — gabungan perbaikan AI lain
Enum `ESKWeather` ganda dihapus (satu definisi di `SKTypesExtra.h`), crash angkat bubu diperbaiki (salin weak pointer sebelum `TArray::Remove`), forward declaration `UStaticMeshComponent`, include `Engine/World.h`/`Engine/LocalPlayer.h`, `AGENTS.md`, `.gitattributes` LFS, copilot-instructions, CI cek semua JSON + enum ganda. Tahap 4 (dunia prosedural + HUD) dipertahankan. APK belum dibuild, kode belum ter-compile Unreal.

## Brief lengkap untuk AI / pengembang lain
Game beneran bukan quest/captcha/web. Aplikasi Android Unreal Engine 5.4. Open world realistis Kalimantan: sungai, hutan, flora, fauna. Gameplay mancing, menjala, bubu udang/ikan/kepiting bakau. Suara hutan/sungai semirip mungkin, aset 3D realistis, optimasi Android, kembangkan sampai realistis. Jangan klaim APK tanpa bukti build. Baca `AGENTS.md` sebelum mengubah.

## Tahap 6 — arsitektur Gemini
Code-First + ADR, Hydro (flow field + buoyancy klotok), Ecology (habitat
spawn), Fishing (line tension + cast math), Audio (bioacoustic driver),
Data Biomes/Ecology, Scripts/Editor Python, shader air gambut
Beer-Lambert, PCG zonasi d_bank + phototropism, copilot-instructions
lengkap, Git LFS penuh, automation test. Lihat
`Docs/TAHAP6_ARSITEKTUR_GEMINI.md`. APK belum dibuild, kode belum
ter-compile Unreal.

## Tahap 7 — siklus mancing playable end-to-end
Cast -> drift arus -> bite habitat -> fight tension -> catch -> inventory ->
jual di pasar, jala/bubu terintegrasi flow field, switching karakter/perahu
klotok, save/load slot lokal, UI UMG inventaris/pasar, automation test.
Lihat `Docs/TAHAP7_SIKLUS_MANCING_PLAYABLE.md`. APK belum dibuild, kode
belum ter-compile Unreal.

## Tahap 8 — aset/animasi/NPC/tutorial/Android
Mesh prosedural runtime, anim state karakter/fauna, dialog+3 quest desa playable, tutorial 10 langkah, preset grafik Android Low/Balanced/High, profiling budget 30 fps. Lihat `Docs/TAHAP8_ASET_ANIMASI_NPC_TUTORIAL_ANDROID.md`. Sinkronisasi PR Copilot #1 ke lokal belum dilakukan (clone terhalang pemeriksaan keamanan); v8 berbasis lokal v7. APK belum dibuild.

## Tahap 9 — dunia besar
Multi-cabang, desa kedua, musim/cuaca ekstrem, fauna AI, ikan detail, toko/upgrade, reputasi/event pasar, foto/ensiklopedia/achievement, ID/EN, aksesibilitas, anti-cheat save, test luas. Lihat Docs/TAHAP9_DUNIA_BESAR.md. APK belum dibuild.

## Tahap 10 — stabilisasi gameplay, save/load, validasi
Save baru memakai versi 8, menyimpan state/progres quest serta checksum payload;
save versi 7 masih dapat dimuat sebagai format lama tanpa progres quest. Load
menolak payload rusak/tidak valid tanpa menerapkan sebagian state. Tangkapan
inventaris kini menggerakkan progres quest dan validasi tanpa Unreal memeriksa
aturan harga/reward, bobot, ID, referensi spesies, resep, serta katalog item.
Rincian, prosedur UE 5.5, dan batasan ada di
`Docs/TAHAP10_STABILISASI_GAMEPLAY_SAVE_TEST.md`.

Validasi yang dapat dijalankan tanpa Unreal:

```sh
python3 Tools/validate_project.py
python3 Scripts/Editor/validate_data.py
```

Kedua validator dijalankan dalam CI. Tes C++ automation mencakup state
quest/save, tetapi belum dijalankan di Unreal pada lingkungan ini. Belum ada
menu, layar pause/game-over/restart yang lengkap atau peta/asset input yang
memungkinkan uji end-to-end; tidak ada klaim compile Editor atau APK berhasil.

## Tahap 11 — perluasan dan validasi

Tahap 11 menambahkan konfigurasi region cabang/streaming, data jadwal dan rute
NPC, dialog quest berbasis state/reputasi, penerapan hadiah Rupiah yang aman,
serta validasi referensi dunia/NPC/quest. Rincian perubahan, prosedur UE 5.5,
dan pekerjaan yang masih belum terimplementasi ada di
`Docs/TAHAP11_PERLUASAN_DUNIA_NPC_EKONOMI_ANDROID.md`. Validasi Python dapat
dijalankan dengan perintah yang sama seperti Tahap 10; tes Automation C++ dan
build Editor/APK belum dijalankan di lingkungan ini.

## Tahap 12 — runtime data, patroli, quest, pasar

Tahap 12 menambah pembacaan JSON runtime untuk region, NPC, dialog quest, dan
katalog pasar, termasuk staging UFS Android; fallback C++ dipakai jika data
tidak lolos validasi. NPC memiliki jadwal/waypoint, patrol berjarak dan dapat
dijeda saat interaksi. Quest mendukung prasyarat, objective berurutan, tracker
HUD, reward/reputasi sekali klaim, serta migrasi progres v8; transaksi barang
pasar atomik menyimpan barang/stok/reputasi di save v9 dan harga mengikuti
cuaca/arus.
Rincian, perintah validator, automation tests, dan batasan verifikasi UE 5.5:
`Docs/TAHAP12_RUNTIME_DATA_PATROL_QUEST_MARKET.md`. Validator proyek/data
dijalankan; C++ automation, compile Editor, dan APK belum dijalankan di
lingkungan ini.

## Tahap 13 — HUD, audio, lokalisasi, aksesibilitas, dan progres

HUD kini menampilkan waktu/cuaca/arus, region-minimap/kompas, uang/reputasi,
quest dan prompt di safe zone dengan DPI scaling. String table JSON ID/EN
memasok UI/tutorial/quest/dialog; preferensi aksesibilitas dan audio tersimpan,
dan achievement/statistik/claim anti-duplikasi ikut save v10. Data event audio
menyediakan bus/MetaSound placeholders tanpa aset suara biner. Validator/CI
mencakup localization, achievement, accessibility, minimap, tutorial dan audio.

Perincian implementasi, hasil validasi yang dapat dijalankan, pemeriksaan UE
5.5 yang masih harus dilakukan, dan fitur yang sengaja belum diklaim selesai
ada di `Docs/TAHAP13_HUD_AUDIO_LOKALISASI_AKSESIBILITAS.md`. Belum ada klaim
compile UE, automation C++, atau APK berhasil.

## Tahap 14 — visual prosedural dan budget Android

`Content/Data/visual_profiles.json` menyimpan palet material gambut/region/
musim, kualitas Low30/Balanced30/High60, efek, seed prosedural dan budget
asset. `SKAndroidGraphicsSettings` menerapkan profil runtime dan battery saver;
dunia placeholder memakai HISM, warna data dan culling. Shader air menyediakan
riak/wake ringan. Tahap 14 juga memperluas validator untuk skema visual dan
peringatan file besar. Niagara, lighting/material final, camera shake, map dan
asset UE tetap perlu dibuat di Editor; data adalah kontrak konfigurasi dan
bukan bukti semua efek sudah tampil. Panduan langkah UE 5.5 dan batasan:
`Docs/TAHAP14_VISUAL_MASTERPIECE_ANDROID.md`.

Validasi Python tetap:

```sh
python3 Tools/validate_project.py
python3 Scripts/Editor/validate_data.py
```

Belum ada klaim compile Unreal, automation C++, profiling Android, atau APK.

## Tahap 15 — memancing, crafting, upgrade perahu, konservasi

Fishing spots regional berbasis waktu/cuaca membatasi spesies yang dipilih
habitat; spesies/tangkapan menggunakan data JSON, tersedia timing hook dan
pilihan lepas/simpan. Crafting memiliki antrean reservasi bahan dan refund saat
batal, output masuk inventaris; pasar menyediakan bahan. Upgrade lambung,
mesin/dayung, kapasitas, lampu dan jaring memberi efek runtime ke perahu.
Konservasi melacak sampah, penanaman, kualitas air, reputasi, multiplier ikan
dan pasar. Kebutuhan pemain kasual, makanan crafted dan istirahat dermaga
tersedia. State Tahap 15 disimpan dengan checksum save v11.

Detail implementasi serta batasan UI, panen hutan, warga, asset dan pengujian
UE 5.5 ada di `Docs/TAHAP15_MEMANCING_CRAFTING_KONSERVASI.md`. Validator Python
dan CI memeriksa kontrak data; compile Unreal, automation C++, playtest dan APK
belum dijalankan atau diklaim.

## Tahap 16 — OmniRoute Copilot repo, lalu Unreal build

OmniRoute kini disediakan sebagai custom agent profile repository resmi di
`.github/agents/omniroute.agent.md`, bersama agen fokus Unreal Builder,
Gameplay, dan QA Validator. OmniRoute adalah profil agent, bukan model bawaan
Copilot atau endpoint eksternal; tidak ada kredensial/provider yang perlu
ditambahkan. Panduan pemilihan agent, alur fase, template issue/PR, dan batas
validasi ada di [`Docs/TAHAP16_OMNIROUTE.md`](Docs/TAHAP16_OMNIROUTE.md).

Prioritas berikut adalah menyelesaikan validasi konfigurasi OmniRoute, lalu
melakukan build Development Editor UE 5.5 dengan log nyata, dilanjutkan map/loop
playable, baru APK dan uji perangkat Android. Proyek tetap berasosiasi dengan UE
5.4 sampai perubahan versi dibuat secara sengaja; tahap ini tidak mengklaim
build Unreal atau APK berhasil. Validasi lokal dan CI:

```sh
python3 Tools/validate_project.py
python3 Scripts/Editor/validate_data.py
python3 Tools/validate_agent_config.py
```

## Tahap 17 — UE 5.5 Android build dan uji rilis

Script lokal tersedia di `Scripts/Build/BuildAndroid.ps1` dan
`Scripts/Build/BuildAndroid.sh`. Proyek tetap berasosiasi dengan UE 5.4;
builder UE 5.5 dipilih melalui `UE_ROOT` secara eksplisit, tanpa migrasi
asosiasi proyek. Build development/shipping, validasi hosted, signing,
batasan map/aset yang belum tersedia, dan checklist QA perangkat dijelaskan
di [`Docs/TAHAP17_ANDROID_BUILD_RELEASE.md`](Docs/TAHAP17_ANDROID_BUILD_RELEASE.md).

Icon dan splash prosedural masih berupa SVG sumber di `Docs/Assets/`. Itu
bukan aset Android yang telah diimpor atau dibundel; tidak ada `.png`, `.umap`,
APK, atau biner lain yang dibuat/di-commit oleh tahap ini. Build Unreal/APK
belum dijalankan di lingkungan tanpa UE 5.5, Android SDK/NDK, dan JDK.

## Tahap 18 — cerita, event dunia, dan ending

`Content/Data/story_world.json` mendefinisikan cerita tiga babak, pilihan
berdampak, event sungai berjadwal/pemicu deterministik, ending bercabang,
epilog, jurnal, galeri kenangan, dan state New Game+. Komponen C++
`USKStoryWorldComponent` menyediakan API untuk wiring UI/event dan menyimpan
state ke save v12 dengan checksum; save v1–v11 tetap dapat dimuat dengan
progres cerita baru diinisialisasi. Validasi memeriksa graph cerita, event,
ending, dan localization ID/EN. Detail dan batas integrasi ada di
[`Docs/TAHAP18_CERITA_EVENT_ENDING.md`](Docs/TAHAP18_CERITA_EVENT_ENDING.md).
Editor UE 5.5, peta/Blueprint, playtest, dan APK tetap perlu diverifikasi
terpisah; tidak ada klaim build berhasil.

## Tahap 19 — QA dan kesiapan rilis

Validator data kini memeriksa referensi dan rentang habitat ikan, kesamaan
profil habitat JSON dengan fallback C++, serta konsistensi zona bioma dan
fototropisme. CI push/PR menjalankan pemeriksaan tersebut bersama validator
proyek, agent, dan packaging Android. Hasil QA, checklist rilis, serta
batasan yang belum diverifikasi dicatat di
[`Docs/TAHAP19_QA_RILIS.md`](Docs/TAHAP19_QA_RILIS.md).

Validasi statis tidak menggantikan compile, Unreal automation, atau playtest.
Map `.umap` belum tersedia di repo; build UE 5.5, automation C++, APK, uji
perangkat, dan profiling Android belum dijalankan atau diklaim berhasil.
Gunakan [`Docs/TAHAP17_ANDROID_BUILD_RELEASE.md`](Docs/TAHAP17_ANDROID_BUILD_RELEASE.md)
untuk langkah build UE 5.5/Android yang disengaja tanpa mengubah asosiasi
proyek UE 5.4 secara diam-diam.
