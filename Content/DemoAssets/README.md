# Aset Demo — Sungai Kalimantan

Paket aset demo prosedural (SVG teks, tanpa ZIP/biner/asset besar) untuk presentasi, HUD, dan placeholder Unreal.

## Isi
- `poster-demo.svg` — key art demo 1920x1080: sungai, klotok, mangrove, matahari terbenam.
- `logo.svg` — logo teks Sungai Kalimantan.
- `ikon-demo.svg` — sprite ikon: perahu, ikan, mangrove, peta, pancing, daun.
- `manifest.json` — daftar aset, ukuran, palet warna, dan petunjuk impor.

## Impor ke Unreal
1. Render SVG ke PNG (mis. 1024/2048 px) di luar repo bila perlu tekstur.
2. Impor PNG sebagai Texture2D; poster untuk menu utama, ikon untuk HUD/minimap.
3. Jangan commit PNG besar/ZIP; sumber kebenaran tetap SVG di folder ini.

## Palet
Sungai `#0e7c86`, daun `#2e7d32`, pasir `#e9c46a`, langit senja `#f4a261`, malam `#123524`.

Lisensi mengikuti lisensi repo.
