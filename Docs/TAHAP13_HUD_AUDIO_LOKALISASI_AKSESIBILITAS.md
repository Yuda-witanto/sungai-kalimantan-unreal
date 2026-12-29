# Tahap 13 — HUD, audio, bahasa, aksesibilitas, dan progres

## Implementasi kode/data

- HUD C++ tetap dipasang oleh `SKGameMode`. Ia menampilkan jam/cuaca, arus
  (cm/s dari `USKRiverFlowFieldSubsystem`), cabang wilayah, penanda minimap
  terdekat dan koordinat UV, peta marker, arah kompas, uang, reputasi, stamina,
  tracker quest, prompt, panel dialog, serta teks notifikasi yang dapat diisi
  dari gameplay. HUD dan panel pasar menggunakan `USafeZone`; DPI memakai
  aturan `ShortestSide`. Tombol jual berpindah ke sisi kanan untuk layout satu
  tangan.
- `localization_id_en.json` adalah string table teks (tanpa `.uasset`) yang
  divalidasi dengan key ID/EN identik. Bahasa ID menjadi fallback, termasuk jika
  key EN runtime hilang. HUD, tutorial, pasar, tracker, judul quest dan dialog
  quest utama membaca terjemahan EN/ID. Data dialog quest memiliki field
  `dialogue_en`; teks lama ID tetap jadi fallback.
- Preferensi UI menyimpan bahasa, skala teks (1.0–1.5), kontras tinggi, satu
  tangan, reduce motion, subtitle, getar dan hemat baterai di `GGameIni`.
  Skala/kontras diterapkan ke HUD dan pasar; hemat baterai menurunkan polling
  status HUD dari 1 Hz ke 0,5 Hz. Preferensi juga ikut save game v10/checksum.
- `SKAudioManager` menyediakan bus Master/Ambience/SFX/Dialogue, volume
  persisten, parameter ducking dialog untuk ambience dan faktor ambience yang
  dapat dikendalikan runtime. `audio_events.json` mendeklarasikan kategori dan
  nama placeholder MetaSound (`MSK_*`) untuk ambience sungai/hutan/hujan,
  dialog, pasar, perahu dan UI/gameplay. Ini metadata/arsitektur—belum ada
  sound class, graph MetaSound, rekaman lapangan atau playback final; tidak ada
  aset biner audio baru.
- Achievement mencakup region eksplorasi, foto, quest, transaksi pasar, dan
  aksi konservasi yang dapat dipanggil gameplay; baung dan hasil bubu memiliki
  jalur unlock dari tangkapan aktual. Counter/region, discovery,
  achievement terbuka dan klaim hadiah sekali pakai disimpan dalam save v10
  serta checksum. Klaim ditolak saat duplikat, ID tidak dikenal, atau overflow.
  Reward achievement hanya diberikan melalui API klaim eksplisit; belum ada
  layar daftar achievement/reward lengkap.
- Tutorial mempertahankan langkah yang maju oleh aksi nyata, kini memakai
  lokalisasi dan memiliki target onboarding lima menit, bantuan kontekstual,
  dan skip. Data minimap/achievement/audio/tutorial ikut runtime UFS.
- Validator data memeriksa duplikasi key JSON, pasangan key terjemahan,
  terjemahan quest, opsi aksesibilitas, event/bus audio, achievement, marker
  minimap dan skema tutorial. Workflow CI tetap menjalankan kedua validator.

## Validasi yang dijalankan

```sh
python3 Tools/validate_project.py
python3 Scripts/Editor/validate_data.py
git diff --check
```

Automation C++ baru: `SungaiKalimantan.Stage13.LocalizationAccessibility` dan
`SungaiKalimantan.Stage13.AchievementAudioMinimap`. Keduanya ditambahkan, tetapi
belum dijalankan karena lingkungan ini tidak menyediakan Unreal Editor/UBT.
Validator Python/CI tidak membuktikan compile C++ atau perilaku perangkat.

## Pemeriksaan manual UE 5.5 yang masih diperlukan

Setelah migrasi proyek dari asosiasi 5.4 ke UE 5.5 secara sengaja:

1. Compile `SungaiKalimantanEditor Win64 Development`, lalu jalankan dua filter
   automation Tahap 13 di Session Frontend.
2. Uji portrait/landscape/tablet cutout, safe-zone Android, DPI, ukuran teks,
   kontras, dan layout satu tangan pada perangkat; proyek saat ini landscape.
3. Ubah bahasa/opsi, restart proses, dan verifikasi config serta save v10/migrasi
   save v9. Uji transaksi reward sekali klaim dan overflow.
4. Pasang rekaman yang berlisensi dan graph MetaSound/SoundClass di editor,
   hubungkan `SKAudioManager` ke mixer, lalu cek ducking dialog dan subtitle
   tersinkron.

Belum ada map/asset gameplay final, menu setting/achievement lengkap, input
touch remapping yang interaktif, pemanggilan haptic lintas perangkat, subtitle
dialog/audio runtime, maupun sound graph/rekaman final. Reduce motion saat ini
menyimpan preferensi tetapi belum mengubah animasi. Tidak diklaim build UE/APK
atau uji Android berhasil.
