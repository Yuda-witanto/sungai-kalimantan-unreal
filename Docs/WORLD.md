# Membangun Peta L_SungaiKalimantan

Koordinat acuan ada di `Content/Data/world_layout.json` (meter; Unreal cm = x100).
Sumbu: sungai mengalir utara-selatan, lebar air ±20 m, permukaan air Z=0.

1. **Level baru** `Content/Maps/L_SungaiKalimantan`, aktifkan World Partition
   bila ingin open world besar; untuk versi pertama satu level biasa cukup
   (±220 x 400 m).
2. **Landscape**: buat landscape ±256x448 m. Ukir alur sungai mengikuti
   `riverSpline` (Landscape Spline / sculpt): dasar sungai Z=-260 cm,
   tebing naik ke +120..140 cm di jarak 20 m dari garis tengah,
   bukit hutan naik bertahap di kejauhan. Ratakan area kampung di sekitar
   (x=21 m, z=0) pada ketinggian ±135 cm.
3. **Air**: plugin Water → Water Body River mengikuti spline yang sama,
   permukaan Z=0. Material air coklat kehijauan (air gambut Kalimantan),
   riak normal bergerak, foam di tepi.
4. **Hutan hujan**: PCG/Foliage instancing — meranti & pohon kanopi tinggi
   di tanah >150 cm, nipah/palem di tepi sungai, akar bakau (mangrove)
   di garis air, pakis & rumput sebagai ground cover. Lihat Docs/ASSETS.md.
   Gunakan LOD dan jarak cull agar ringan di Android.
5. **Kampung lanting**: 5 rumah panggung kayu di titik `houses`, dermaga
   papan dari x=3,5..17 m pada z=-2,2..2,2 (dek Z=145 cm), perahu jukung
   bermotor di titik `boat`, peti & drum di dermaga.
6. **Cahaya & langit**: DirectionalLight (matahari) + SkyAtmosphere +
   ExponentialHeightFog + SkyLight. `BP_DayWeatherManager` (turunan
   ASKDayWeatherManager) memutar matahari mengikuti DayMinutes,
   menyalakan lampu rumah & kunang-kunang (Niagara) saat malam,
   dan mengaktifkan hujan Niagara + suara hujan saat Weather=Hujan.
7. **Fauna**: bekantan di dahan titik `bekantanTrees`, enggang terbang
   melintasi sungai (spline melingkar), buaya muara berpatroli di air
   z=-95..15 m, ikan melompat + riak acak, kupu-kupu di tepi hutan.
8. **Spawn**: PlayerStart di dermaga (x=7 m, z=0) menghadap barat ke sungai.
9. **Audio**: MetaSound/ambient — sungai (volume menurut jarak ke air),
   hutan & burung siang, kodok senja/malam, hujan, percikan, kicau enggang.
