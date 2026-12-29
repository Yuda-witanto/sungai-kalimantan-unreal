# Data

`species.json` adalah sumber tabel spesies. Di editor: buat DataTable `DT_Species`
(row struct `FSKSpeciesRow`) lalu impor JSON ini (atau isi manual mengikuti isinya),
kemudian tetapkan DT_Species ke properti `SpeciesTable` pada komponen Fishing
di `BP_PlayerCharacter`.

`world_layout.json` berisi koordinat spline sungai, dermaga, rumah lanting,
dan titik spawn dalam satuan meter (kalikan 100 untuk cm Unreal) untuk
membangun peta `L_SungaiKalimantan` mengikuti Docs/WORLD.md.

`world_branches.json` menyimpan ID cabang/POI, rentang koordinat region dalam
cm Unreal, waktu tempuh dari cabang utama, serta parameter streaming/culling
vegetasi. `npc_village.json` menyimpan jadwal dan rute POI untuk NPC;
`dialogue_quests.json` menyimpan pemberi, target, hadiah, dan baris dialog
termasuk varian reputasi. Jalankan `python3 Scripts/Editor/validate_data.py`
untuk memeriksa bentuk dan referensi tersebut. Data ini belum otomatis dimuat
oleh runtime; konfigurasi properti komponen di editor tetap diperlukan.
