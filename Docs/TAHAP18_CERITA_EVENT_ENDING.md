# Tahap 18 — Cerita utama, event dunia, dan ending bercabang

Tahap 18 menambahkan alur cerita tiga babak Kampung Lanting, pilihan dengan
konsekuensi reputasi/konservasi/ekonomi, jadwal event dunia deterministik,
ending dan epilog NPC/region, jurnal, galeri kenangan, statistik pilihan, serta
New Game+ ringan. Semua konten berada di
[`Content/Data/story_world.json`](../Content/Data/story_world.json); teks UI,
dialog, pilihan, jurnal, kenangan, dan epilog memakai localization ID `id`/`en`
di `Content/Data/localization_id_en.json`.

## Runtime

`USKStoryWorldComponent` dipasang pada `ASKPlayerCharacter`. Ia membaca JSON
melalui `USKRuntimeDataSubsystem` dan menyediakan API Blueprint untuk
menampilkan teks node, memilih opsi, membaca jurnal/galeri, menanyakan event
aktif, mencatat event selesai, mengevaluasi ending, dan memulai New Game+.
Pilihan memperbarui reputasi desa dan uang inventaris secara tervalidasi serta
menyimpan skor/flag cerita. Quest yang diklaim dihitung dari jalur reward quest
yang sudah ada. Ending hanya dapat dipilih di node terminal; ending selalu
memiliki fallback agar progres tidak terkunci.

Panggil `GetActiveWorldEvents(WorldDay, MinuteOfDay, Region, Rain01,
ConservationScore)` dari pengendali waktu/dunia. Fungsi ini murni dan
deterministik untuk input yang sama: hari pertama, interval pengulangan, menit,
region, curah hujan, skor konservasi, dan flag cerita menentukan hasil tanpa
RNG. `RecordWorldEvent` mencatat event yang telah dituntaskan ke jurnal dan
galeri, serta mencegah pengulangan event yang sama pada siklus progres saat
ini. Integrasi visual/animasi event tetap thin wiring Blueprint; peta dan
asset UE belum tersedia di repo.

## Save dan kompatibilitas

Save baru memakai versi 12. Save v1–v11 tetap diterima dengan checksum lama,
progres cerita dimulai pada node awal, dan data cerita baru tidak dibaca sebagai
payload legacy. Save v12 menyertakan node/flag cerita, hitungan pilihan,
jurnal/kenangan, event tuntas, ending, skor, quest, serta jumlah New Game+ di
dalam checksum payload. Load memvalidasi semua ID dan rentang sebelum
menerapkan state; versi masa depan dan referensi cerita invalid ditolak.

New Game+ mengembalikan alur/flag/skor/event ke awal dan menaikkan penghitung
NG+, sementara hitungan pilihan, jurnal, dan galeri tetap tersedia sebagai
rekam jejak.

## Validasi dan batasan

`Scripts/Editor/validate_data.py` memeriksa graph tiga babak (ID unik,
referensi, keterjangkauan, siklus, node terminal), referensi localization,
jadwal/pemicu event, ending dan fallback. Automation tests mencakup pilihan,
efek, penjadwalan event, ending, state save, dan NG+.

Pemeriksaan data yang dapat dijalankan:

```sh
python3 Tools/validate_project.py
python3 Scripts/Editor/validate_data.py
python3 Tools/validate_agent_config.py
```

Ini bukan bukti compile Unreal atau uji playable. Build Development Editor UE
5.5 tetap memerlukan instalasi/toolchain UE 5.5 pada Windows serta log UBT
aktual. Proyek tetap berasosiasi dengan UE 5.4; tidak ada migrasi versi, map,
Blueprint, binary, APK, atau build yang diklaim/dibuat pada tahap ini.
