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

## Penyimpanan progres
Karakter menyediakan fungsi Blueprint `SaveProgress` dan `LoadProgress`.
`SaveProgress` menyimpan posisi, hasil tangkapan, dan uang ke save slot lokal
Android bersama quest dan stats; data otomatis dimuat saat karakter mulai.
Hubungkan fungsi simpan ke tombol jeda/simpan di Blueprint. Sistem tidak
mengunggah data pemain.

Stats nelayan juga tersimpan: stamina dan lapar memengaruhi aktivitas,
tangkapan memberi XP, level menaikkan kapasitas bawaan, dan inventaris menolak
muatan yang melebihi batas. Hubungkan event volume sungai ke `SetSwimming`
agar konsumsi stamina renang aktif.
