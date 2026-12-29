# Tahap 12 — runtime data, patroli, rantai quest, dan transaksi

## Implementasi

- `USKRuntimeDataSubsystem` membaca `Content/Data/world_branches.json`,
  `dialogue_quests.json`, `npc_village.json`, dan `market_catalog.json` dari
  direktori Content. Dokumen JSON yang tidak dapat dibaca atau tidak memiliki
  bentuk akar yang diharapkan tidak diteruskan ke konsumen; komponen tetap
  memakai nilai bawaan C++ Tahap 11 dan menulis log tanpa menyalin payload
  pengguna ke log.
- `world_branches.json` mengisi ulang region runtime, termasuk batas terbuka
  (`null`). Data patrol NPC memuat jendela jadwal dan waypoint dalam cm.
  Aktor NPC memakai tick 10 Hz, berhenti jauh dari pemain, berhenti selama
  `BeginInteraction`, dan mengikuti waypoint terdekat berurutan. Kecepatan
  turun secara deterministik sesuai hujan dan sampel `USKRiverFlowFieldSubsystem`.
- Dialog quest memakai JSON valid saat runtime, dengan fallback quest C++
  Tahap 11 jika dokumen gagal validasi. Prasyarat hanya membuka quest lanjutan
  setelah hadiah quest sebelumnya diklaim. Setiap quest dapat memiliki banyak
  objective spesies/count; HUD menampilkan objective aktif dan diperbarui
  lewat delegate, tanpa polling per frame. Data objective boleh membatasi hujan
  dan kecepatan arus; progress tangkapan menggunakan kondisi cuaca dan satu
  sumber arus yang sama.
- Klaim reward memberi uang satu kali dan reputasi desa. Save baru memakai
  versi 9, menyimpan barang pasar, stok, dan reputasi, serta mengikutsertakan
  state tersebut dalam checksum payload. Loader tetap menerima v7/v8; progress quest v8
  dipetakan ke objective baru bila objectives berurutan menggunakan spesies
  lama. v7 tetap memulai quest dari default, sesuai perilaku sebelumnya.
- Katalog pasar memakai `market_catalog.json`. Beli/jual memvalidasi jumlah,
  dana, stok, batas stok, dan overflow sebelum mutasi; transaksi gagal tidak
  mengubah uang, barang, atau stok. Harga dibatasi dan faktor lingkungan
  deterministik: `clamp(1 + 0.12 * rain - 0.08 * clamp(flow/300, 0, 1),
  0.8, 1.2)`. Penjualan hasil tangkapan juga menolak transaksi yang tidak dapat
  dibayar penuh, alih-alih menghapus hasil dengan pembayaran parsial.
- `Config/DefaultGame.ini` men-stage `Content/Data` sebagai UFS untuk Android
  melalui `ProjectPackagingSettings` (`Path="Data"` relatif terhadap Content).
  Data tetap file JSON teks; tidak menambah asset `.uasset`/`.umap`.
- `ASKGameMode` memakai satu `ASKDayWeatherManager` bila level belum
  menyediakannya, supaya jadwal NPC dan kondisi quest/pasar mempunyai sumber
  waktu/cuaca runtime.

## Validasi dan tes

Jalankan dari root repository:

```sh
python3 Tools/validate_project.py
python3 Scripts/Editor/validate_data.py
git diff --check
```

`validate_data.py` kini mencakup waypoint NPC dalam cm, jadwal, ID dan siklus
prasyarat quest, objective serta batas hujan/arus, katalog harga/stok, dan
referensi yang sudah divalidasi sebelumnya. Workflow `.github/workflows/
unreal-ci.yml` tetap menjalankan kedua validator pada push dan pull request.
Automation C++ menambah pemeriksaan chain/objective/legacy progress,
transaksi atomik, harga cuaca/arus, serta parsing region/patroli. Filter UE yang
relevan mencakup `SungaiKalimantan.Stage8.QuestTutorial` dan
`SungaiKalimantan.Stage9`.

## Verifikasi UE 5.5 dan batasan

Tidak ada Unreal Engine/UBT dalam lingkungan ini, jadi automation C++, compile
Editor, startup map, dan APK tidak dijalankan atau diklaim berhasil. Pada
Windows, setelah konversi proyek 5.4 ke UE 5.5 secara sengaja, jalankan:

```bat
"<UE_5.5>\Engine\Build\BatchFiles\Build.bat" SungaiKalimantanEditor Win64 Development "<repo>\SungaiKalimantan.uproject" -WaitMutex
```

Lalu jalankan filter automation di atas lewat Session Frontend. Verifikasi
manual juga perlu memastikan folder `Content/Data` terlihat sebagai UFS pada
Android, mengatur `DataId` setiap aktor NPC, menguji rute tanpa NavMesh (gerak
waypoint saat ini memakai input karakter lurus), dan menghubungkan interaksi
UI ke `BeginInteraction`/`EndInteraction`. Map final, navigasi, serta perilaku
perangkat belum tersedia di repo untuk uji end-to-end.
