# Tahap 17 — Build Android UE 5.5 dan rilis uji

## Batasan dan audit

Tahap ini menambahkan build automation tanpa mengubah asosiasi proyek:
`SungaiKalimantan.uproject` tetap `EngineAssociation: 5.4`, sementara scripts
menuntut instalasi UE 5.5 yang dipilih eksplisit lewat `UE_ROOT`. Target Game,
Editor, Build.cs, module/plugin list, package name, arm64, SDK level, Vulkan,
orientasi landscape, dan UFS staging telah diperiksa secara statis.

Audit menemukan dan memperbaiki satu error C++ yang pasti: cabang validasi
`needs` sebelumnya berada setelah `else` final pada loader runtime data, yang
membuat sintaks C++ tidak valid. Pemeriksaan statis bukan bukti compile.

Project menunjuk peta `/Game/Maps/L_SungaiKalimantan`, tetapi file
`Content/Maps/L_SungaiKalimantan.umap` belum ada. Jangan buat atau commit peta
biner lewat tugas ini. Buat dan uji peta di Unreal Editor sebelum menyatakan
startup/playable berhasil; packaging/cook dapat gagal atau aplikasi tidak
memiliki peta awal yang valid sampai aset tersedia. Build UE, cook, APK, dan
uji perangkat belum diklaim berhasil.

`Content/Data/` mencakup berkas runtime, termasuk string table ID/EN, dan
`DefaultGame.ini` men-stage direktori tersebut sebagai UFS. JSON pada root
`Data/` diperiksa validator, tetapi loader runtime saat ini membaca
`Content/Data/`; jangan menganggap semua JSON root otomatis dimuat di Android.

## Prasyarat

- Unreal Engine **5.5** terpasang penuh, termasuk Android platform support dan
  Android SDK/NDK setup yang direkomendasikan oleh instalasi UE tersebut.
- Android SDK, NDK, JDK yang dipasangkan dengan instalasi UE; set environment:
  - `UE_ROOT` — direktori instalasi UE 5.5.
  - `ANDROID_SDK_ROOT` (atau `ANDROID_HOME`).
  - `ANDROID_NDK_ROOT` (atau `NDKROOT`).
  - `JAVA_HOME` — JDK yang dipasangkan/disetujui untuk UE 5.5.
- Python 3; workflow memasangnya lewat `actions/setup-python`.
- Untuk Shipping saja: path keystore eksternal dan alias/password lewat
  environment. Keystore tidak boleh berada di Git atau sebagai workflow
  artifact.

Script memeriksa versi UE 5.5, keberadaan UBT/UAT launcher, direktori
SDK/NDK/JDK, dan keystore Shipping sebelum build. UE/UBT tetap memvalidasi
kompatibilitas toolchain sebenarnya. Output dan log berada di
`Saved/AndroidBuild/` (di-ignore Git).

## Build lokal

Linux:

```sh
export UE_ROOT="/opt/UnrealEngine-5.5"
export ANDROID_SDK_ROOT="$HOME/Android/Sdk"
export ANDROID_NDK_ROOT="$ANDROID_SDK_ROOT/ndk/<versi-yang-dipasangkan-dengan-UE>"
export JAVA_HOME="/path/ke/JDK-yang-dipasangkan-dengan-UE"
bash Scripts/Build/BuildAndroid.sh Development
```

Windows PowerShell:

```powershell
$env:UE_ROOT = "C:\Program Files\Epic Games\UE_5.5"
$env:ANDROID_SDK_ROOT = "$env:LOCALAPPDATA\Android\Sdk"
$env:ANDROID_NDK_ROOT = "$env:ANDROID_SDK_ROOT\ndk\<versi-yang-dipasangkan-dengan-UE>"
$env:JAVA_HOME = "C:\path\ke\JDK-yang-dipasangkan-dengan-UE"
.\Scripts\Build\BuildAndroid.ps1 -Configuration Development
```

Kedua script menjalankan UnrealBuildTool untuk target Game Android arm64 lalu
AutomationTool `BuildCookRun` untuk cook, stage, pak, dan archive Development
atau Shipping. APK/output diletakkan di `Saved/AndroidBuild/output/<config>/`;
log UBT dan UAT terpisah di `Saved/AndroidBuild/logs/`. Script tidak mengubah
EngineAssociation dan tidak mengklaim hasil sebelum proses UE benar-benar
selesai.

### Shipping dan signing

Shipping memerlukan environment berikut dan gagal sebelum build jika ada yang
tidak diset/valid:

```text
ANDROID_KEYSTORE=/path/yang-tidak-ada-di-repo/release.keystore
ANDROID_KEY_ALIAS=<alias>
ANDROID_KEYSTORE_PASSWORD=<secret>
ANDROID_KEY_PASSWORD=<secret>
```

Script menambahkan sementara nilai tersebut ke `Config/DefaultEngine.ini`
agar Android packaging UE dapat membacanya, menghapus nilai dari log, lalu
memulihkan file konfigurasi pada akhir proses (termasuk saat error normal).
Jalankan hanya satu build per checkout; jangan jalankan paralel pada workspace
yang sama. Pada self-hosted runner, gunakan workspace terisolasi dan keystore
di disk runner yang aksesnya dibatasi. Jangan `echo` password atau mengaktifkan
diagnostic logging yang menampilkan konfigurasi rahasia.

## GitHub Actions

`.github/workflows/android-build.yml` selalu menjalankan validasi pada
`ubuntu-latest` ketika workflow dipicu manual. Build UE hanya berjalan jika
`run_android_build` dipilih, pada runner self-hosted Windows dengan label
`self-hosted`, `Windows`, `X64`, `unreal-5.5`, dan `android`. Siapkan runner
tersebut dengan UE 5.5 dan toolchain Android yang benar-benar terpasang.

Set repo variables `UNREAL_5_5_ROOT`, `ANDROID_SDK_ROOT`,
`ANDROID_NDK_ROOT`, `JAVA_HOME`, `ANDROID_KEYSTORE_PATH`, dan
`ANDROID_KEY_ALIAS`. Untuk Shipping, set repo Actions secrets
`ANDROID_KEYSTORE_PASSWORD` dan `ANDROID_KEY_PASSWORD`. Keystore tersedia di
path eksternal pada runner; workflow tidak mengunggah artifact APK/AAB. Jangan
gunakan runner hosted untuk Unreal build tanpa lisensi/instalasi/toolchain
UE yang disediakan dan disetujui.

Hosted validator ringan juga dijalankan CI di
`.github/workflows/unreal-ci.yml` untuk push/PR; ini bukan build Unreal/APK.

## Konfigurasi aplikasi

- Package: `com.peluangku.sungaikalimantan`.
- Version awal: `0.1.0`, code `1`; naikkan `VersionCode` untuk setiap rilis uji
  baru yang diinstal di perangkat.
- Target Android arm64 saja, minimum SDK 26, target SDK 34, Vulkan aktif dan
  OpenGL ES3 nonaktif.
- Orientasi landscape sesuai gameplay/HUD saat ini.
- Tidak ada permission lokasi, kamera, mikrofon, atau storage tambahan yang
  diminta aplikasi pada tahap ini. Tambahkan hanya bila fitur nyata
  membutuhkannya dan diperiksa.
- Icon dan splash placeholder procedural disediakan sebagai
  `Docs/Assets/android-icon-placeholder.svg` dan
  `Docs/Assets/android-splash-placeholder.svg`. SVG tersebut adalah sumber
  teks, bukan raster/icon Android siap-paket; impor/konversi dan tetapkan di
  pengaturan Android Unreal saat aset UI final tersedia. Tidak ada binary
  placeholder yang di-commit.

## Checklist QA perangkat

Catat model perangkat, versi Android, APK/config/version code, tanggal, dan
hasil. Jangan tandai lulus tanpa uji perangkat fisik.

- [ ] `adb install -r <APK>` berhasil; aplikasi terlihat dan dapat dihapus.
- [ ] First launch mencapai peta/menu tanpa crash; periksa `adb logcat`.
- [ ] Save lalu tutup paksa/restart; load mempertahankan state dan menolak
      save invalid secara aman.
- [ ] Quest: mulai, progres, reward sekali saja, lalu load ulang.
- [ ] Pasar: beli/jual, stok/uang atomik, hasil tetap benar setelah load.
- [ ] Mancing: cast, drift/bite/fight/catch, inventaris dan data spesies benar.
- [ ] Pause/resume, rotasi/orientasi, tombol system/back, dan interupsi aplikasi.
- [ ] Ukur FPS/frame time, suhu, penggunaan memori dan baterai pada sesi
      berulang; catat profil Low/Balanced yang dipakai. Jangan mengklaim budget
      lolos tanpa pengukuran.
- [ ] Simpan crash/ANR log (`adb logcat -b crash`, `adb bugreport` bila perlu),
      versi build, langkah reproduksi, dan perangkat.

## Validasi tanpa Unreal

Dari root repo:

```sh
python3 Tools/validate_project.py
python3 Scripts/Editor/validate_data.py
python3 Tools/validate_agent_config.py
python3 Tools/validate_android_build.py
shellcheck Scripts/Build/BuildAndroid.sh
```

Validator statis menguji kontrak konfigurasi dan JSON. Build C++, cook, package,
APK install, save/load end-to-end, dan performa hanya dapat dinyatakan lulus
dengan log/build/perangkat nyata.
