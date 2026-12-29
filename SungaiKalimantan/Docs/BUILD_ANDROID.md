# Build APK Android (Unreal Engine 5.4)

## Prasyarat di komputer build

- Unreal Engine 5.4 (Epic Games Launcher)
- Visual Studio 2022 + workload "Game development with C++"
- Android Studio (versi yang direkomendasikan UE 5.4) dengan:
  - Android SDK Platform 34, Build-Tools 34
  - Android NDK r25b (25.1.8937393)
  - JDK 17 (bundel Android Studio)
- Jalankan `Engine/Extras/Android/SetupAndroid.bat` dari folder instalasi UE
  untuk mengatur ANDROID_HOME, NDKROOT, JAVA_HOME secara otomatis.
- HP Android arm64, Android 8.0+ (API 26+), USB debugging aktif untuk tes.

## Langkah

1. Buka `SungaiKalimantan.uproject`, pastikan proyek ter-build tanpa error
   (Build → Build Solution di Visual Studio, konfigurasi Development Editor).
2. Buat peta `Content/Maps/L_SungaiKalimantan` (Docs/WORLD.md) dan Blueprint
   (Docs/BLUEPRINTS.md). DefaultEngine.ini sudah menunjuk peta & GameMode ini.
3. Project Settings → Platforms → Android:
   - Package Name: `com.peluangku.sungaikalimantan` (sudah di DefaultEngine.ini)
   - Minimum SDK 26, Target SDK 34, arm64 saja, Vulkan.
   - Configure Now bila ada peringatan SDK/NDK.
4. Untuk tes cepat di HP: toolbar Play → dropdown → Android device,
   atau Platforms → Android → Package Project → pilih folder output.
5. Hasil: `Android_ASTC/SungaiKalimantan-arm64.apk` (+ .bat installer).
   Pasang manual: `adb install -r SungaiKalimantan-arm64.apk`.
6. Rilis Play Store: Project Settings → Android → centang
   "Generate bundle (AAB)" dan isi keystore rilis, lalu Package Project lagi.

## Build Windows (untuk tes desktop)

Platforms → Windows → Package Project. Kontrol WASD + mouse + Spasi sudah
disiapkan lewat Enhanced Input (Docs/BLUEPRINTS.md).

## Catatan performa Android

- Target 30-60 fps di HP kelas menengah: gunakan LOD + HLOD untuk hutan,
  foliage instancing (PCG), tekstur ASTC, shadow CSM terbatas,
  dan matikan fitur renderer berat di DefaultEngine.ini (sudah diatur dasar).
- Uji di perangkat nyata sejak awal; emulator tidak mewakili GPU HP.
