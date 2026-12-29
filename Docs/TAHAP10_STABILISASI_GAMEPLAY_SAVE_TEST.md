# Tahap 10 — stabilisasi gameplay, save/load, dan pengujian

## Perubahan

- Tangkapan yang diterima `SKInventoryComponent` memajukan quest aktif pada
  pemain. ID spesies quest kini sama dengan ID hasil tangkapan.
- Save baru memakai versi 8 dan menyimpan posisi, uang, tangkapan, alat, bubu,
  waktu, lama bubu direndam, serta status/progres quest. Checksum mencakup isi gameplay utama;
  checksum ini pemeriksaan korupsi sederhana, **bukan** perlindungan anti-cheat
  kriptografis.
- Load memvalidasi versi, uang, waktu, enum, posisi, tangkapan, lokasi bubu,
  checksum, dan state quest sebelum menerapkan data. Slot kosong, file yang
  gagal dibaca, versi tidak didukung, atau payload invalid mengembalikan
  `false`; pemanggil harus mempertahankan state permainan saat ini/fallback ke
  state awal. Format v7 diterima sebagai format lama dan quest di-reset ke
  kondisi awal karena data quest memang tidak tersedia di versi tersebut.
- Inventaris menolak tangkapan invalid, menghindari nilai uang negatif, dan
  membatasi penjumlahan agar tidak overflow.
- `validate_data.py` memeriksa duplikasi ID, harga/reward/kuantitas, batas berat,
  referensi spesies quest, resep, dan katalog upgrade. CI menjalankan validator
  proyek serta data.

## Verifikasi yang tersedia

Jalankan dari root repository:

```sh
python3 Tools/validate_project.py
python3 Scripts/Editor/validate_data.py
```

Tes otomatis C++ berada di `Source/SungaiKalimantan/Tests/`; termasuk tes
progres/restore quest serta versi save. Jalankan di UE melalui **Tools →
Test Automation** atau Session Frontend dengan filter `SungaiKalimantan`.
Validator Python tidak meng-compile C++ dan tidak menggantikan tes tersebut.

## Checklist manual Unreal Engine 5.5

1. Buat salinan kerja dan buka `SungaiKalimantan.uproject` di UE 5.5. Proyek
   masih mendeklarasikan asosiasi 5.4; lakukan konversi/upgrade yang disarankan
   editor secara eksplisit, bukan mengubah versi tanpa memeriksa hasilnya.
2. Dari Developer Command Prompt jalankan:

   ```bat
   "<UE_5.5>\Engine\Build\BatchFiles\Build.bat" SungaiKalimantanEditor Win64 Development "<repo>\SungaiKalimantan.uproject" -WaitMutex
   ```

   Simpan log. Hanya log build aktual dapat membuktikan compile berhasil.
3. Jalankan tes `SungaiKalimantan.Stage8.QuestTutorial` dan
   `SungaiKalimantan.Fishing.NetBubuSave` di Automation. Pastikan tes baru
   tentang tangkapan dan pemulihan quest lulus.
4. Setelah map/pawn dan input yang dibutuhkan tersedia, uji tangkapan melalui
   alat, penerimaan quest, progres sampai siap diklaim, lalu save/load melalui
   `SaveManager`. Bandingkan inventaris, uang, lokasi, alat, bubu, waktu, dan
   status quest sebelum/sesudah load.
5. Uji slot kosong, hapus/korupsi salinan slot uji, dan ubah checksum atau
   field payload di slot uji. `LoadNow` harus mengembalikan `false`, tidak
   mengubah state aktif, dan caller harus memakai state awal/fallback.
6. Setelah implementasi UI tersedia, uji rangkaian menu → gameplay → pause →
   save/load → game-over/restart dan pastikan state yang disengaja dipertahankan.

## Batasan dan risiko tersisa

- UE Editor/UBT tidak tersedia di lingkungan perubahan ini. Tes C++ dan build
  Editor belum dijalankan; APK juga belum dibangun.
- Repository belum memiliki map `.umap`, Blueprint final, dan aset Enhanced
  Input yang dibutuhkan untuk membuktikan gameplay di editor. HUD/world
  procedural yang ada tetap dipertahankan.
- Menu utama, alur pause, layar game-over/restart, serta UI save/load end-to-end
  belum tersedia, jadi transisi tersebut belum dapat diklaim terimplementasi.
- Format versi 7 tidak memiliki quest state/checksum payload; ia dimuat sebagai
  legacy dan tidak dapat memulihkan progres quest lama. Checksum bukan keamanan
  anti-cheat terhadap penyerang yang dapat mengubah save dan menghitung ulang.
- Persistensi belum mencakup season/weather, reputasi, upgrade, achievement,
  tutorial, atau state perahu; UI utama/pause/game-over juga belum ada.
