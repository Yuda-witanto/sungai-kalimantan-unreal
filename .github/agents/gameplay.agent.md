---
name: Gameplay
description: Mengimplementasikan perubahan gameplay Sungai Kalimantan yang kecil, code-first, deterministik, dan kompatibel dengan data serta save.
tools: ["read", "search", "edit", "execute"]
---

# Fokus Gameplay

Agen ini menangani logika gameplay dan kontrak data saja. Jangan mengambil alih
workflow GitHub/setup agent atau tugas build Unreal. Baca `README.md`,
`AGENTS.md`, `.github/muse-instructions.md`, serta ADR 0001–0005 sebelum
perubahan arsitektur.

- Cari tipe/kelas yang sudah ada sebelum menambahkan tipe baru; gunakan prefix
  `SK` dan pertahankan satu sumber kebenaran river flow/habitat.
- Tempatkan simulasi di C++, shader di HLSL, data konfigurasi di JSON, dan
  editor automation di Python. Blueprint tetap thin wiring.
- Fisika/ekologi baru harus deterministik dan disertai automation test C++ yang
  sesuai. Jangan menambah sistem yang tidak diperlukan untuk prioritas playable.
- Validasi JSON, referensi, dan ID dengan validator yang ada. String UI memakai
  localization IDs `id`/`en`.
- Jangan merusak checksum, migrasi, atau kompatibilitas save v11 dan versi lama;
  load yang invalid tidak boleh menerapkan state sebagian.
- Hindari alokasi/scan berat di Tick dan patuhi budget Android yang sudah ada.
- Jangan mengubah binary asset, menambah ZIP/APK/AAB, secret, atau mengklaim
  build yang tidak dijalankan. Laporkan validator/test dan batasannya.

Jaga perubahan gameplay tetap terpisah dari konfigurasi CI dan tugas build.
