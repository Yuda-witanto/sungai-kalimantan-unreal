# Tahap 11 — perluasan dunia, NPC, quest, dan validasi

## Perubahan pada tahap ini

- `SKWorldExpansionComponent` kini memakai daftar region yang dapat diedit
  (`FSKWorldBranchRegion`) untuk pemetaan cabang dan waktu perjalanan. Default
  lama tetap tersedia; `world_branches.json` menambahkan batas region, waktu
  perjalanan, serta parameter cell/culling/kerapatan vegetasi untuk konfigurasi
  editor. JSON belum dimuat otomatis saat runtime.
- ID pemberi pada quest diselaraskan dengan NPC di `npc_village.json`.
  Data NPC kini memuat jadwal dan rute patroli; validator mengecek bentuk data,
  jam, referensi POI, serta referensi pemberi quest.
- Dialog quest dapat memberi baris alternatif pada reputasi tinggi/rendah dan
  kembali ke baris sesuai state quest bila varian tidak tersedia. Klaim hadiah
  melalui `ClaimQuestReward` menerapkan Rupiah ke inventaris satu kali, menolak
  overflow, dan mengembalikan XP kepada pemanggil. API `ClaimQuest` lama tetap
  tersedia. Komponen belum mengaplikasikan XP ke sistem progresi.
- `SKMarketComponent` menolak nilai/demand/multiplier invalid, membatasi harga
  agar tidak overflow, dan mengabaikan input hari pasar non-finite.
- Save baru default ke versi 8. Loader tetap menerima v7 sebagai format legacy;
  tidak ada perubahan field atau aturan migrasi save.
- `validate_data.py` kini memvalidasi jadwal NPC, dialog/referensi quest,
  wilayah cabang, POI, dan batas profil streaming. Workflow CI yang sudah ada
  menjalankan validator proyek dan data pada push/PR.

## Verifikasi

Validasi yang dijalankan dari root repository:

```sh
python3 Tools/validate_project.py
python3 Scripts/Editor/validate_data.py
git diff --check
```

Automation test Unreal ditambahkan/diperluas:

- `SungaiKalimantan.Stage8.QuestTutorial`: dialog reputasi, fallback, hadiah,
  anti-duplikasi, dan overflow inventaris.
- `SungaiKalimantan.Stage9`: pemetaan cabang/waktu perjalanan dan harga pasar.
- `SungaiKalimantan.Fishing.NetBubuSave`: default versi save baru serta
  kompatibilitas versi 7/8.

Tes C++ tersebut belum dijalankan karena Unreal Editor/UBT tidak tersedia di
lingkungan ini. Untuk verifikasi manual di Windows dengan UE 5.5, konversi
proyek 5.4 secara sengaja lalu jalankan:

```bat
"<UE_5.5>\Engine\Build\BatchFiles\Build.bat" SungaiKalimantanEditor Win64 Development "<repo>\SungaiKalimantan.uproject" -WaitMutex
```

Setelah compile, jalankan tiga filter Automation di atas. Buat salinan save v7
dan v8 untuk memastikan migrasi/pemulihan tidak mengubah state aktif ketika
payload invalid. Uji jalur perahu, spawn dan perangkat Android pada map uji
sebelum mengaktifkan streaming/culling; repo belum memiliki map `.umap` dan
asset final untuk uji gameplay/device.

## Batasan dan risiko yang tersisa

- Region, rute patroli, profil streaming, dan sebagian data dialog masih
  memerlukan konfigurasi editor/Blueprint; belum ada loader JSON runtime.
  `BranchAt` memakai region yang dapat diedit tetapi bukan World Partition atau
  streaming level aktual. Belum ada geometri semua cabang/desa yang playable.
- NPC memiliki jadwal/rute di data, tetapi AI patrol dan pemilihan dialog
  langsung dari JSON belum berjalan. Quest yang ada belum membentuk rantai
  prasyarat, dan state gagal/ulang belum diimplementasikan.
- Pasar masih menghitung harga jual hasil tangkapan; katalog harga barang,
  stok pedagang, dan transaksi beli belum terintegrasi.
- Safe spawn berbasis validasi `d_bank`, lifecycle pause/resume, safe area UI,
  dan optimasi material/texture pada perangkat belum dibuktikan. Siklus hujan/
  kabut dan dampaknya tetap perlu pengujian di map/perangkat.
- Format save tetap v8 agar kompatibel. Season, reputasi, stok pasar, dan
  state NPC/streaming tidak dipersistenkan. Checksum save bukan proteksi
  kriptografis anti-cheat.
- Validator Python memeriksa data yang ada, bukan compile C++ atau kualitas
  aset/runtime. Tidak ada klaim build Editor, APK, frame-rate, atau uji
  perangkat berhasil.
