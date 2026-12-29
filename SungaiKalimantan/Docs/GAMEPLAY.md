# Gameplay

## Alat
- **Pancing**: lempar ke air → tunggu sambaran (tanda "!") → tekan TARIK
  dalam 1,25 dtk → minigame jarum: berhenti di zona hijau (42-58%) untuk
  pasti dapat, kuning 55%, merah lepas. Ikan besar/langka = jarum lebih cepat.
  Spesies: jelawat, baung, patin, haruan, lais, toman, belida (langka).
- **Jala**: tebar di air dangkal, 1-4 ekor kecil sekaligus
  (seluang, sepat, betok, udang sungai). Cooldown penataan jala.
- **Bubu**: pasang maks. 3 di air, matang ±45 dtk, angkat untuk
  udang galah, kepiting bakau, udang sungai, belut rawa.

## Dunia hidup
- Waktu berjalan (1 jam game = 45 dtk nyata): fajar, siang, senja, malam
  (lampu rumah + kunang-kunang).
- Cuaca berganti: cerah / mendung / hujan. Ikan lebih aktif saat
  fajar, senja, dan hujan (ActivityFactor).
- Buaya muara berpatroli; bekantan & enggang sebagai fauna ambient.
- Stamina pulih saat tidak berenang dan tidak kelaparan; aksi alat memakai
  stamina. Kelaparan turun perlahan dan mencegah pemulihan stamina saat nol.
  Atur `SetSwimming` dari overlap volume sungai agar renang menguras stamina.

## Ekonomi & target
- Tiap tangkapan punya berat (kg) & nilai Rupiah (harga/kg per spesies,
  lihat species.json). Jual semua di dermaga.
- Target harian: mis. 5 ikan + 3 udang + 1 kepiting → bonus uang,
  target berikutnya naik.
- Quest desa diterima melalui NPC, melacak tangkapan spesies tertentu, dan
  memberi Rupiah otomatis saat jumlah target terpenuhi. Maksimal tiga quest
  aktif; progres dan quest yang selesai ikut tersimpan.
- Setiap tangkapan yang berhasil memberi XP. Ambang XP kumulatif mengikuti
  `progression.json` (100, 400, 900, 1600, 2500); naik level menambah kapasitas
  bawaan 2 kg. Inventaris menolak hasil yang melampaui kapasitas dan menjaga
  tangkapan bubu tetap utuh sampai bisa diangkat.
- Progres tersimpan lokal di perangkat: posisi pemain, isi keranjang, dan
  uang, quest, dan stats nelayan. Panggil `SaveProgress` dari tombol
  Simpan/jeda di Blueprint; progres dimuat otomatis saat karakter mulai.
  Belum ada sinkronisasi cloud.
