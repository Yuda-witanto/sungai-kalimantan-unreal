# PCG zonasi d_bank + phototropism

Data: `Data/Biomes/biome_zones.json`. Logika penempatan murni:
`Scripts/Editor/pcg_biome_placement.py` (`plan_placements`, seed 20261230).

- Zona 0-3 m dari tepian: lumpur basah (RVT), nipah, rasau, bakau, akar
  napas, kayu tumbang berlumut.
- Zona 3-18 m riparian: pandan sungai, pakis, rotan; pohon condong
  4-14 derajat ke arah ruang cahaya sungai (phototropism tilt bias).
- Zona 18-80 m hutan gambut: meranti, ulin, jelutung, ramin; kanopi
  berlapis emergent/canopy/understory + macro-variation anti-tiling.

Di editor: PCG Graph membaca d_bank dari spline sungai (sampler yang sama
dengan `USKRiverFlowFieldSubsystem`), kemiringan lereng, dan RVT lumpur
basah. World Partition + Data Layers + HLOD saat tile diperluas ke 1 km.
