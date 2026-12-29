# Tahap 16 — OmniRoute Copilot repository agent

Tahap 16 menyiapkan OmniRoute sebagai **custom agent profile repository**
resmi di `.github/agents/omniroute.agent.md`. Ini bukan model bawaan Copilot,
bukan provider inference, dan tidak membutuhkan endpoint atau credential
tambahan. Profil hanya dapat dipakai bila fitur custom agents tersedia pada
akun/repository Copilot.

## Memilih agent di GitHub

1. Pastikan branch yang akan dipakai berisi `.github/agents/*.agent.md`.
2. Di repository, buka **Agents** (bila tersedia) dan pilih **OmniRoute** saat
   memulai tugas. Alternatifnya, buka issue dan gunakan kontrol **Assign to
   Copilot**/**Agents** untuk memilih custom agent jika pilihan itu ditampilkan.
3. Jika tidak ada pilihan custom agent, periksa akses/fitur Copilot repository
   dan default branch. Jangan menganggap profile ini mendaftarkan model/provider
   eksternal atau membuat availability otomatis.
4. Gunakan agen pendukung hanya untuk lingkup spesifik:
   - **Unreal Builder**: konfigurasi dan bukti build UE/Android.
   - **Gameplay**: logika gameplay, data contracts, dan save.
   - **QA Validator**: pemeriksaan read-only, validator, serta laporan bukti.
   - **OmniRoute**: executor satu tugas repo dengan cakupan umum.

Instruksi bersama ada di [`.github/muse-instructions.md`](../.github/muse-instructions.md).
Profil ini tidak mengubah lisensi, fitur game, atau binary asset.

## Alur fase

Urutan kerja yang diminta:

1. **OmniRoute** — finalisasi profil agent, instruksi bersama, template, dan
   validasi konfigurasi repo.
2. **Unreal build** — setelah fase agent selesai, verifikasi Development Editor
   dengan Unreal Engine 5.5 dan log UBT nyata. Proyek saat ini berasosiasi UE
   5.4; perubahan asosiasi harus eksplisit. Lihat
   [`BUILD_ANDROID.md`](BUILD_ANDROID.md).
3. **Playable loop** — map uji, input/HUD, lalu satu siklus mancing.
4. **Android package/device** — packaging APK/AAB dan uji nyata baru sesudah
   fase sebelumnya lulus. Jangan pernah mengklaim artefak yang tidak dibuat.

## Validasi lokal dan CI

Jalankan dari root repository:

```sh
python3 Tools/validate_project.py
python3 Scripts/Editor/validate_data.py
python3 Tools/validate_agent_config.py
```

Workflow `.github/workflows/unreal-ci.yml` menjalankan ketiganya sebagai
pemeriksaan ringan. `.github/workflows/copilot-setup-steps.yml` mengatur
checkout dan Python untuk Copilot; tidak memasang dependency atau memakai
cache karena tidak ada dependency project yang perlu diunduh/di-cache. Validator
konfigurasi memakai PyYAML bila tersedia, atau Ruby/Psych sebagai fallback.
Kedua workflow tidak compile Unreal atau membuat APK.

Issue template `Tahap berikutnya` mengumpulkan konteks, kriteria penerimaan,
kompatibilitas save/data, dan bukti. Pull request template mewajibkan checklist
merge aman. Label saran untuk triase: `phase`, `needs-validation`, `save-data`,
dan `android-build`; label tersebut perlu dibuat/diaktifkan melalui pengaturan
label repository sebelum digunakan. Reviewer harus menolak klaim build tanpa
log dan memeriksa binary/secret sebelum merge.

Tidak ada klaim compile Unreal, automation C++, profiling Android, atau APK
berhasil sebagai bagian dari Tahap 16.
