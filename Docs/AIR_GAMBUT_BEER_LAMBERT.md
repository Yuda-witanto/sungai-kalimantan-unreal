# Air gambut Beer-Lambert

Sungai Kalimantan = blackwater amber kecokelatan (tanin + sedimen), bukan
biru Karibia. HLSL: `Shaders/PeatWater.ush` — `PeatWaterColor(Riverbed,
DepthM, FoamFactor)`, koefisien redaman per meter R 0.55 / G 1.35 / B 2.60
(biru & hijau habis duluan), hamburan sedimen, edge foam pucat kecokelatan
di akar/kayu tumbang, depth-based mud fade dari kedalaman medan arus
(`USKRiverFlowFieldSubsystem::SampleRiver().DepthCm`).

Di editor: buat `M_PeatWater`, Custom node `#include "/Project/PeatWater.ush"`
(daftarkan `Shaders/` di Project Settings > Rendering > Additional Shader
Directories), SceneDepth untuk DepthM, foam dari jarak ke tepian d_bank.
Kalibrasi koefisien hanya lewat look-dev referensi sungai gambut asli.
