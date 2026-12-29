# Data

`species.json` adalah sumber tabel spesies. Di editor: buat DataTable `DT_Species`
(row struct `FSKSpeciesRow`) lalu impor JSON ini (atau isi manual mengikuti isinya),
kemudian tetapkan DT_Species ke properti `SpeciesTable` pada komponen Fishing
di `BP_PlayerCharacter`.

`world_layout.json` berisi koordinat spline sungai, dermaga, rumah lanting,
dan titik spawn dalam satuan meter (kalikan 100 untuk cm Unreal) untuk
membangun peta `L_SungaiKalimantan` mengikuti Docs/WORLD.md.

Buat DataTable `DT_Quests` memakai row struct `FSKQuest`. Isi ID baris dari
field `id` pada `quests.json`, petakan `target` ke `TargetSpecies`, `count`
ke `RequiredCount`, dan `reward` ke `RewardRupiah`. Tetapkan DataTable itu
pada `BP_PlayerCharacter.Quests.QuestTable`; panggil `StartQuest` dengan ID
baris ketika pemain menerima tugas dari NPC.
