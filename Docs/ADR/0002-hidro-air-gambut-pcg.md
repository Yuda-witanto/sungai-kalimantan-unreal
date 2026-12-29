# ADR-0002: Hidrodinamika, air gambut, zonasi PCG d_bank

Status: diterima (tahap 6, arsitektur Gemini).

USKRiverFlowFieldSubsystem adalah satu-satunya sumber arus/kedalaman/d_bank (profil parabolik thalweg + eddy tepian). USKKlotokBuoyancyComponent: 8 probe Archimedes + drag kuadratik + propulsi peka arus. Air gambut Beer-Lambert amber/cokelat (Shaders/PeatWater.ush), dilarang biru Karibia. Bioma PCG zonasi d_bank 0-3/3-18/18-60+ m + phototropism tilt ke sungai, seed deterministik 20261230, World Partition + HLOD saat peta diperluas.
