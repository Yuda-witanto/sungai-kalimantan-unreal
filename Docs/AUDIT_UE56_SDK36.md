# Audit Langkah 1 — Migrasi UE 5.6 + Android SDK 36 (Issue #28)

Status: audit saja. EngineAssociation, SDK, workflow, dan konfigurasi TIDAK diubah di langkah ini. Tidak ada klaim build/compile/APK berhasil.

## Temuan versi saat ini
| Area | Saat ini | Bukti |
|---|---|---|
| EngineAssociation | `5.4` | `SungaiKalimantan.uproject` |
| Plugin aktif | EnhancedInput, Water, Niagara, PCG, ProceduralMeshComponent | `.uproject` |
| Workflow Android | “Unreal 5.5 Android build”, runner self-hosted `unreal-5.5`, var `UNREAL_5_5_ROOT` | `.github/workflows/android-build.yml` |
| Job default CI | `validate` saja; job `android` hanya bila `ENABLE_UNREAL_BUILD=true` | workflow yang sama |
| Min/Target SDK | Min 26, Target 34 | `Config/DefaultEngine.ini` |
| ABI/renderer | Arm64 saja, Vulkan, `bBuildForArm64=True` | `Config/DefaultEngine.ini` |
| Package | `com.yudawitanto.sungaikalimantan`, versi `0.1.0` | `Config/DefaultEngine.ini` |
| Config/Android | tidak ada folder khusus | `Config/` |
| Script build | `Scripts/Build/BuildAndroid.ps1`, `BuildAndroid.sh` | `Scripts/Build/` |
| ZIP lama | `sungai-kalimantan-unreal-v10.zip` 294 KB masih di `main` | root repo; jangan hapus di issue ini |

Inkonsistensi: `.uproject` 5.4 vs workflow/README 5.5. Samakan dulu sebelum lompat ke 5.6.

## Target resmi UE 5.6 (Epic)
Sumber: https://dev.epicgames.com/documentation/unreal-engine/android-development-requirements-for-unreal-engine
- UE 5.6: Android Studio Koala 2024.1.2, SDK **34** (min & rekomendasi), NDK **r27c**.
- Sejak UE 5.5: NDK r27, page size 16 KB didukung, min SDK 26.
- Target SDK 35 (Play, sejak 31 Agu 2025) memerlukan UE 5.7+ menurut Epic; SDK **36 belum menjadi rekomendasi resmi UE 5.6**.
- Android 16 = API/SDK 36: https://developer.android.com/about/versions/16

## Kesimpulan risiko SDK 36 di UE 5.6
Menargetkan SDK 36 di UE 5.6 adalah override eksperimental di luar rekomendasi Epic: risiko Gradle/AGP/JDK tidak cocok, perubahan perilaku Android 16, dan penolakan/ketidakpastian Play. Jangan jadikan default tanpa bukti log build + uji perangkat.

## Opsi keputusan koordinator
1. **Aman (disarankan):** UE 5.6 + SDK 34 resmi, NDK r27c, Studio Koala; siapkan lompat UE 5.7+ untuk target 35/36.
2. **Eksperimen:** branch khusus UE 5.6 + compile/target SDK 36, catat Gradle/AGP/JDK persis, uji install di Android 16; gagal = revert, bukan klaim.
3. **Langsung Play-ready:** evaluasi UE 5.7/5.8 untuk target SDK terbaru.

## Rencana langkah berikutnya (1 issue = 1 agen = 1 branch = 1 PR, maks 2 paralel)
- Langkah 2: samakan `.uproject` 5.4, workflow 5.5, README — putuskan baseline.
- Langkah 3: branch migrasi UE 5.6 (EngineAssociation + workflow label/var `UNREAL_5_6_ROOT` + script), SDK tetap 34, NDK r27c.
- Langkah 4: verifikasi plugin Water/Niagara/PCG/EnhancedInput di 5.6, perbaiki deprecation C++ bila ada log.
- Langkah 5: eksperimen SDK 36 terpisah (compile/target, Gradle/AGP/JDK, perilaku Android 16) ATAU migrasi UE 5.7+.
- Langkah 6: QA perangkat nyata + 16 KB page size + Vulkan/Arm64, lampirkan log sebelum klaim apa pun.

## Larangan yang dipatuhi
Tanpa commit ke `main`, tanpa ZIP/biner/APK/secret/API key baru, tanpa klaim build.
