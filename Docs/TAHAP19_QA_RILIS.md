# Tahap 19 — QA dan kesiapan rilis

Tahap ini menambah pemeriksaan statis untuk kontrak ekologi yang sebelumnya
hanya diperiksa sebagai JSON valid. `Scripts/Editor/validate_data.py` kini
memastikan referensi spesies habitat tersedia, rentang nilai habitat masuk
akal, profil `fish_habitat.json` sama dengan fallback C++, zona `d_bank`
kontigu, flora memiliki data yang dibutuhkan, dan arah fototropisme menghadap
kanal. Workflow `.github/workflows/unreal-ci.yml` sudah menjalankan validator
data tersebut pada push dan pull request.

## Validasi otomatis

Jalankan dari root repo:

```sh
python3 Tools/validate_project.py
python3 Scripts/Editor/validate_data.py
python3 Tools/validate_agent_config.py
python3 Tools/validate_android_build.py
```

Validator memeriksa struktur proyek, kontrak JSON/data, profil agent dan
tautan dokumen lokal, serta konfigurasi/script packaging Android. Hasil lolos
validator statis bukan bukti kode C++ berhasil dikompilasi atau gameplay sudah
berjalan. Automation tests C++ berada di
`Source/SungaiKalimantan/Tests/` dan harus dijalankan lewat Unreal Editor.

## Checklist QA sebelum rilis

- [ ] Build target Development Editor UE 5.5 dan simpan log UBT; asosiasi
      proyek tetap UE 5.4 sampai migrasi disengaja.
- [ ] Jalankan automation group `SungaiKalimantan` di Editor.
- [ ] Buat/pakai map uji, lalu mainkan onboarding dan satu siklus memancing,
      menjala, memasang serta mengambil bubu.
- [ ] Uji quest/cerita/event, NPC, pasar, crafting, konservasi, HUD, audio,
      pilihan bahasa ID/EN, preferensi aksesibilitas, dan batas layar sentuh.
- [ ] Uji save/load round-trip, migrasi save yang didukung, checksum, dan
      penolakan save rusak tanpa perubahan state parsial.
- [ ] Build APK sesuai
      [`panduan Android UE 5.5`](TAHAP17_ANDROID_BUILD_RELEASE.md), instal pada
      perangkat fisik, lalu catat crash/ANR, FPS/frame-time, memori, suhu, dan
      baterai. Checklist perangkat terperinci ada di dokumen yang sama.
- [ ] Jangan tandai performa atau kesiapan rilis lulus tanpa log build dan
      hasil perangkat nyata.

## Batasan yang belum diverifikasi

Repo belum menyertakan map `.umap` maupun aset final yang diperlukan untuk
memastikan startup dan loop permainan end-to-end. Lingkungan validasi ini
tidak menyediakan Unreal Editor/UBT atau perangkat Android; karena itu build
Editor UE 5.5, automation C++, playtest, APK, dan profiling perangkat belum
dijalankan. Tahap ini tidak menyatakan proyek siap rilis.

Untuk kontrol dan cara menjalankan build secara manual, lihat
[`Docs/BUILD_ANDROID.md`](BUILD_ANDROID.md), [`Docs/WORLD.md`](WORLD.md), dan
[`Docs/BLUEPRINTS.md`](BLUEPRINTS.md). Saat map belum tersedia, belum ada
prosedur Play yang dapat memverifikasi permainan playable dari awal sampai
akhir.
