# Tahap 14 — visual prosedural dan budget Android

Tahap ini menambahkan fondasi visual yang dapat di-review sebagai teks. Tidak
ada `.uasset`, `.umap`, APK, mesh, tekstur, atau ZIP baru. Placeholder runtime
tetap bukan pengganti aset final fotorealistik dan hasil belum dapat dinilai
sebagai “masterpiece” sebelum look-dev dan profiling pada perangkat nyata.

## Konfigurasi dan implementasi

`Content/Data/visual_profiles.json` adalah konfigurasi visual versi 1 yang
distage bersama folder `Content/Data`:

- Palet material air gambut, lumpur, kayu, daun dan perahu memakai nilai RGB
  amber/earth-tone. Parameter absorpsi per meter mempertahankan redaman kanal
  hijau/biru yang lebih kuat; validator menolak palet air yang dominan biru.
- Palet region dan musim, seed `20261230`, batas culling/instans, efek ringan
  dan preset `low30`, `balanced30`, `high60` disimpan bersama data.
- Preset mencantumkan resolusi, FPS, bayangan, kerapatan vegetasi, jarak,
  kabut, refleksi sederhana, exposure/FOV, jumlah efek dan budget draw-call,
  segitiga, serta memori tekstur. Komponen grafik memuat preset tervalidasi
  melalui `SKRuntimeDataSubsystem`; data yang hilang/rusak memakai default C++.
  Battery saver memakai profil Low30.
- `SKProceduralWorldBuilder` memakai warna data, seed, batas pohon dan cull
  distance. Grup instans memakai HISM; air dan kanopi tidak memiliki collision,
  sedangkan tepian, kayu dan batang memakai collision sederhana.
- `Shaders/PeatWater.ush` tetap menyediakan Beer-Lambert dan menambah fungsi
  warna berparameter untuk variasi musim, riak konsentris dan wake murah.

Field jumlah hujan/daun/kunang-kunang/asap adalah kontrak budget untuk sistem
efek. Belum ada Niagara system atau emitter CPU runtime yang dibuat karena
proyek belum memiliki asset editor; jangan mengartikan angka tersebut sebagai
efek yang sudah terlihat. `camera_fov` diterapkan oleh preset. `camera_shake`
disimpan sebagai opsi profil tetapi belum ada shake asset/runtime producer.
Refleksi material aktual juga perlu disambungkan ke graph air yang dibuat di
Editor; preset hanya menyiapkan quality switch.

## Authoring di Unreal Editor 5.5

Proyek masih menyatakan EngineAssociation 5.4. Buat salinan kerja dan konfirmasi
migrasi ke UE 5.5 dengan sengaja sebelum menyimpan asset versi baru.

1. Buat `M_PeatWater` dari `Shaders/PeatWater.ush`. Jadikan translucent atau
   single-layer water hanya setelah mengecek biaya pada Android; untuk baseline
   mid-range gunakan opaque/masked surface, depth fade kecil, roughness tinggi
   dan satu reflection path sederhana. Masukkan nilai absorption/scatter
   sebagai parameter material, bukan warna air Karibia.
2. Buat material instance lumpur/kayu/daun/perahu dari palet JSON. Gunakan
   region tint sebagai multiplier warna albedo, wet/dry tint sebagai parameter
   yang dapat diganti saat musim berubah, dan variasikan roughness tanpa
   menambah banyak material unik. Uji warna di daylight dan mendung.
3. Buat satu Directional Light, Sky Atmosphere dan Exponential Height Fog.
   Hubungkan rotasi/intensitas matahari dengan `SKDayWeatherManager.DayMinutes`;
   naikkan fog secara halus saat pagi/hujan. Exposure harus dikunci atau
   dibatasi agar air amber tidak meloncat warna. Jangan menambah volumetric fog
   di preset Low30.
4. Untuk Wake/riak, gunakan fungsi shader baru dengan input posisi perahu,
   waktu dan arah arus; hindari spawn actor per riak. Buat Niagara rain splash,
   daun jatuh, kunang-kunang malam dan asap dapur hanya pada Balanced/High,
   batasi spawn sesuai JSON, matikan pada Low30, dan siapkan material/mesh
   CPU fallback sederhana tanpa collision. Jangan memakai Tick per partikel.
5. Ganti basic shapes HISM dengan mesh PBR yang memiliki LOD dan collision
   sederhana. Pertahankan satu grup material per kategori, cull foliage pada
   jarak profil, dan validasi akses dermaga/perahu dengan collision walk-test.
   Seed harus tetap deterministik ketika region dan jumlah instans sama.
6. Tambahkan camera shake kecil melalui Camera Shake asset dengan opsi
   `camera_shake`; hormati reduce-motion/aksesibilitas. FOV preset sudah
   diterapkan, tetapi framing quest, transisi naik/turun perahu dan shake
   membutuhkan wiring kamera/quest di map editor.

## Budget, audit, dan validasi

`visual_profiles.json` menetapkan batas per preset dan batas authoring: tekstur
2048 px, mesh 50 ribu segitiga, file warning 25 MB, hard reject 100 MB. Validator
data memeriksa schema, nilai finite/range, preset, material/warna air, seed,
budget serta melaporkan file besar. Angka ini adalah gate konservatif proyek,
bukan pengukuran GPU/VRAM aktual; revisi sesudah profiling device.

Jalankan dari root repository:

```sh
python3 Tools/validate_project.py
python3 Scripts/Editor/validate_data.py
```

Automation test `SungaiKalimantan.Stage14.VisualProfiles` mencakup parsing
atomik, preset high, battery saver dan penolakan JSON invalid. Validator Python
dan CI dapat dijalankan tanpa Unreal; test automation C++ membutuhkan Unreal
Editor. Audit manual sebelum mengirim asset: cari alokasi/actor scan di Tick,
pastikan instans/collision/cull benar, jalankan `stat unit`, `stat gpu`,
`stat rhi`, profile GPU dan memori tekstur di HP target pada 30 fps.

Belum ada bukti compile UE 5.5, automation test C++, uji visual editor, profiling
perangkat, atau APK. CI repository menjalankan validator Python saja.
