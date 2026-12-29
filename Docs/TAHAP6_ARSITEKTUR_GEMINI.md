# Tahap 6 — arsitektur Gemini diterapkan

Code-First (ADR-0001): logika di C++/HLSL/Python/JSON/Markdown, Blueprint
hanya thin wiring. Baru di tahap ini:

- `Source/SungaiKalimantan/Hydro/` — `USKRiverFlowFieldSubsystem`
  (arus thalweg + eddy, kedalaman, d_bank bertanda) dan
  `USKKlotokBuoyancyComponent` (8 probe Archimedes, drag kuadratik,
  propulsi + kemudi peka arus, RPM untuk audio).
- `Source/SungaiKalimantan/Ecology/` — `USKHabitatSpawnSubsystem`
  (kecocokan habitat, bukan RNG datar; arwana rare event).
- `Source/SungaiKalimantan/Fishing/` — `USKLineTensionComponent`
  (pegas teredam + umpan hanyut) dan `USKCastTrajectoryMath`.
- `Source/SungaiKalimantan/Audio/` — `USKBioacousticParameterDriver`
  (gain MetaSounds dari jam/hujan/perahu/d_bank).
- `Source/SungaiKalimantan/Tests/` — automation test deterministik.
- `Data/Biomes/`, `Data/Ecology/` — zonasi flora, habitat ikan, audio diurnal.
- `Scripts/Editor/` — penempatan PCG, validasi data, material air gambut.
- `Shaders/PeatWater.ush` + `Docs/AIR_GAMBUT_BEER_LAMBERT.md`.
- `Docs/ADR/0001..0005`, `Docs/PCG_ZONASI_DBANK.md`.
- `.github/copilot-instructions.md` lengkap, `.gitattributes` LFS penuh.

Konteks akun: repo di `Yuda-witanto`, Copilot Student tercatat di
`yudawitan-peluang` — pastikan collaborator/Copilot aktif sebelum Copilot
Agent jalan. Codespaces storage penuh (reset 1 Jan 2027) dan memang tidak
cocok untuk Unreal Editor; build utama di laptop Windows Lenovo lokal
(spek GPU/RAM/SSD belum diketahui). Muse = coding agent.

Belum ter-compile Unreal, APK belum dibuild (lingkungan ini tanpa
Unreal/Android SDK). Berikutnya: build Development Editor di laptop,
vertical slice 500 m sungai, satu siklus mancing, baru APK.
