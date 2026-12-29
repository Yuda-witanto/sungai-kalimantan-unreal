# Blueprint di Atas Kelas C++

Kelas C++ sudah berisi logika; Blueprint mengisi mesh, animasi, dan UI.

- **BP_PlayerCharacter** (parent ASKPlayerCharacter)
  - Skeletal mesh nelayan + topi tudung, ransel; AnimBP: idle/jalan/lempar
    pancing/tebar jala; socket tangan kanan untuk joran.
  - Enhanced Input: IMC_Default (WASD/joystick sentuh = IA_Move,
    geser layar/mouse = IA_Look, tombol aksi/Spasi = IA_Primary,
    1/2/3 atau tombol alat = IA_ToolRod/Net/Trap).
  - Komponen Fishing: SpeciesTable = DT_Species, BubuTrapClass = BP_BubuTrap.
  - Bind event Fishing.OnBite/OnCaught/OnEscaped ke HUD & suara.
- **BP_BubuTrap** (parent ASKBubuTrap): mesh anyaman bambu, pelampung oranye,
  bendera; Niagara riak saat matang; penanda di minimap.
- **BP_DayWeatherManager** (parent ASKDayWeatherManager): putar matahari,
  warna langit/kabut per jam, hujan Niagara, lampu rumah, kunang-kunang.
  Setiap tick salin GetActivityFactor() ke Fishing.ActivityFactor pemain.
- **WBP_HUD**: jam & cuaca, uang, target harian, kompas, minimap
  (render target / peta 2D dengan penanda pemain, dermaga, bubu),
  pemilih alat (Pancing/Jala/Bubu), tombol aksi besar, joystick sentuh,
  tanda "!" saat ikan menyambar, bar jarum minigame reel
  (zona hijau 42-58%), kartu hasil tangkapan.
- **WBP_Inventory**: daftar tangkapan (ikon, nama, kg, nilai), total,
  tombol "Jual Semua" aktif hanya dekat dermaga.
- **BP_DockSellZone**: volume trigger di dermaga; menampilkan prompt jual.
- **BP_Crocodile**: mesh buaya, patroli spline sungai, peringatan HUD
  bila pemain <13 m. (Tidak menyerang di versi pertama.)
- **BP_Hornbill / BP_Bekantan**: fauna ambient beranimasi sederhana.
