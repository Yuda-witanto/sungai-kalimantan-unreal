# Tahap 15 — memancing, crafting, upgrade perahu, konservasi

Tahap 15 menambahkan gameplay C++ dan data JSON tanpa asset biner. Data runtime
tetap berada di `Content/Data/` dan distage sebagai UFS Android.

## Fitur dan integrasi

- `fishing_spots.json` membatasi spesies per cabang sungai dan rentang waktu /
  hujan. Bobot habitat dari `USKHabitatSpawnSubsystem` tetap menentukan peluang
  antarspesies yang diizinkan. Tangkapan, berat, kategori, harga per kg dan
  status langka memakai `species.json`; `HookAtTiming` menyediakan jendela
  sentuh. `SetReleaseNextCatch` memilih lepas atau simpan pada akhir fight.
  Simpanan masuk ke inventaris, pasar dan objective tangkapan; ikan lepas tetap
  ditemukan di jurnal.
- `SKCraftingComponent` memuat resep, menahan bahan saat masuk antrean maksimal
  lima job, memproses satu job aktif, dan mengembalikan bahan jika antrean
  dibatalkan. Hasil   masuk ke barang inventaris pemain. Bahan bisa dibeli dari
  pasar, dipindahkan dari hadiah barang quest melalui `ImportMaterialGoods`,
  atau diberikan oleh interaksi panen Blueprint melalui `AddMaterial`.
  Resep mencakup umpan, alat, bekal, bibit dan kit perbaikan.
- Upgrade perahu memakai `tool_shop_upgrades.json`: prasyarat, biaya progresif
  dan level maksimum. `ASKBoatPawn::ApplyUpgradeEffects` mengubah daya dorong,
  drag terhadap arus, konsumsi bahan bakar, kapasitas, jaring, durability dan
  parameter visual material/lampu. Kit hasil crafting dapat memperbaiki
  integritas lambung; level upgrade masuk save v11.
- `SKRiverConservationComponent` menyimpan sampah, pohon, kualitas air regional
  dan event ID anti-duplikasi. Sampah dapat dibersihkan tanpa biaya; bibit hasil
  crafting dapat ditanam. Aksi menambah reputasi dan memicu delegate untuk event
  warga, memperbaiki multiplier aktivitas ikan serta harga pasar.
- `SKCharacterStatsComponent` memiliki laju lapar/stamina kasual yang dapat
  dimatikan dalam `player_needs.json`; bekal crafted memulihkan keduanya dan
  istirahat dermaga memulihkan stamina. Data crafting, level upgrade,
  konservasi, kebutuhan dan antrian aktif disimpan dengan checksum save v11;
  save lama tetap dapat dimuat.

## Validasi dan automation

Jalankan dari root repository:

```sh
python3 Tools/validate_project.py
python3 Scripts/Editor/validate_data.py
```

Validator data memeriksa spesies, spot, resep/bahan/hasil, prasyarat upgrade,
katalog pasar, kualitas konservasi, serta parameter kebutuhan pemain. CI
menjalankan kedua validator. Automation `SungaiKalimantan.Stage15.*` mencakup
reservasi/refund antrean crafting, save-state crafting, prasyarat/efek upgrade,
aksi konservasi anti-duplikasi dan save-state, data spot/spesies, serta timing
input memancing. Automation C++ belum dijalankan di lingkungan tanpa Unreal.

## Verifikasi UE 5.5 dan batasan

Proyek masih menyatakan EngineAssociation `5.4`. Pada Windows dengan UE 5.5,
konfirmasi migrasi proyek secara sengaja lalu jalankan:

```bat
"<UE_5.5>\Engine\Build\BatchFiles\Build.bat" SungaiKalimantanEditor Win64 Development "<repo>\SungaiKalimantan.uproject" -WaitMutex
```

Simpan log UBT sebelum menyatakan compile berhasil. Lingkungan ini tidak
menyediakan UnrealBuildTool/Editor, jadi compile dan automation C++ belum
terverifikasi. Tidak ada peta/Blueprint interaksi final, mesh/material final,
UI crafting/konservasi, panen hutan yang berdiri sendiri, atau NPC warga yang
menampilkan event; Blueprint dapat memanggil API komponen, tetapi integrasi UI
dan visual akhir masih perlu authoring di Editor. Parameter material upgrade
baru bekerja jika material menyediakan nama scalar tersebut. Multiplier harga
konservasi memakai region pemain saat transaksi, bukan region historis
tangkapan. Tidak ada klaim build APK atau playtest perangkat.
