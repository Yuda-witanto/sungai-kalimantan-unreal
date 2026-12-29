# Data

`species.json` adalah sumber tabel spesies. Di editor: buat DataTable `DT_Species`
(row struct `FSKSpeciesRow`) lalu impor JSON ini (atau isi manual mengikuti isinya),
kemudian tetapkan DT_Species ke properti `SpeciesTable` pada komponen Fishing
di `BP_PlayerCharacter`.

`world_layout.json` berisi koordinat spline sungai, dermaga, rumah lanting,
dan titik spawn dalam satuan meter (kalikan 100 untuk cm Unreal) untuk
membangun peta `L_SungaiKalimantan` mengikuti Docs/WORLD.md.
