# Instruksi bersama agent — Sungai Kalimantan

Gunakan instruksi ini bersama `README.md` dan `AGENTS.md`. Sebelum perubahan
arsitektur, baca semua ADR relevan di `Docs/ADR/`. Target proyek adalah game
Android Unreal Engine; file proyek saat ini berasosiasi dengan UE 5.4, sementara
verifikasi build berikutnya direncanakan pada UE 5.5. Jangan menyamakan rencana
dengan hasil build atau mengubah asosiasi versi secara diam-diam.

## Prioritas fase

1. Selesaikan dan validasi konfigurasi custom agent repo OmniRoute.
2. Setelah tahap agent beres, lakukan build Development Editor UE 5.5 dengan
   toolchain yang terpasang dan simpan log aktual.
3. Buat/verifikasi map uji dan satu siklus gameplay mancing.
4. Baru lakukan packaging APK/AAB dan pengujian pada perangkat Android nyata.

Jangan lompat fase atau mengatakan Unreal build/APK sukses tanpa bukti yang
benar-benar dihasilkan. CI Python tidak meng-compile Unreal dan tidak membuat
APK. Jangan commit ZIP, `.uasset`/`.umap`, APK/AAB, file build, atau asset besar.
Jangan menghapus fitur yang sudah ada atau mengubah lisensi.

## Arsitektur dan data

- Code-first (ADR-0001): simulasi/gameplay di C++, shader di HLSL, editor
  automation di Python, konfigurasi di JSON. Blueprint hanya thin wiring.
- Baca `Docs/ADR/0001..0005`. Prefix tipe baru `SK`; cari duplikasi lebih dulu.
  Jangan membuat salinan sumber kebenaran river flow, habitat, buoyancy,
  fishing-line physics, atau audio driver yang telah ditetapkan.
- Gunakan data-driven contracts dan stable IDs. UI, tutorial, quest, dan teks
  baru harus direferensikan dengan localization ID yang konsisten untuk `id`
  dan `en`, lalu divalidasi; jangan menyebar string tampilan literal.
- Jaga save compatibility: checksum tetap diverifikasi, migrasi versi lama
  dipertahankan, dan load invalid ditolak tanpa menerapkan sebagian state.
  Perubahan schema harus eksplisit, diuji, dan dapat membaca save yang didukung
  proyek (termasuk v11).
- Logika fisika/ekologi baru wajib punya deterministic C++ automation test.
  Gunakan const correctness, `UE_LOG(LogSungai, ...)`, dokumentasi satuan, dan
  hindari alokasi dinamis atau scan actor berat di `Tick()`.

## Visual dan performa Android

Pertahankan realisme air gambut amber/cokelat hitam; jangan membuat air biru
Karibia atau rendering kartun. Patuhi profil kualitas, culling, dan budget
mobile yang sudah ada. Jangan mengasumsikan kemampuan laptop/GPU atau
meningkatkan Nanite/Lumen tanpa spesifikasi dan pengukuran. Klaim performa hanya
berdasarkan pengukuran yang benar-benar dilakukan.

## Validasi dan PR aman

Jalankan ketiga pemeriksaan berikut dari root repository dan laporkan hasil
masing-masing:

```sh
python3 Tools/validate_project.py
python3 Scripts/Editor/validate_data.py
python3 Tools/validate_agent_config.py
```

Jalankan test lain yang sudah ada dan relevan. Jangan menambah dependency hanya
untuk validasi kecil jika dapat memakai tool yang tersedia. Review diff untuk
scope, secret, perubahan save/data, binary, dan output build sebelum PR.
Checklist PR wajib menyatakan validator yang berhasil/gagal/dilewati dan
menjelaskan bukti build bila build diklaim.

## Batas OmniRoute

OmniRoute adalah custom agent profile repository, bukan model bawaan Copilot,
credential, atau endpoint. Jangan mengarang/meminta secret OmniRoute. Jika
custom agent tidak tersedia di UI akun/repository, jelaskan keterbatasan
availability dan jangan menggantinya dengan integrasi provider yang tidak
diminta. Panduan memilih agent ada di
[`Docs/TAHAP16_OMNIROUTE.md`](../Docs/TAHAP16_OMNIROUTE.md).
