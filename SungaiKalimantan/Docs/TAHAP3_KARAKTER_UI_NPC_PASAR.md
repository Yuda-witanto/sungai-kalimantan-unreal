# Tahap 3 — Karakter, UI sentuh, minimap, NPC, pasar, crafting, progresi
- Karakter: stamina/lapar/berenang/beban/level (`SKCharacterStatsComponent`); stamina aksi dipakai pancing/jala/bubu, renang menguras stamina, hasil tangkapan memberi XP, kapasitas angkut membatasi inventaris, dan stat tersimpan lokal. Animasi jalan-lari-renang-lempar jala-pasang bubu dibuat di Blueprint.
- UI sentuh Android: joystick kiri, kamera geser kanan, tombol konteks besar, ganti alat, minimap, kompas, inventaris, peta penuh. Safe-area & skala tombol untuk HP kecil.
- Minimap: marker dermaga/pasar/kampung/bakau/rawa/hulu/bubu pemain (`SKMinimapComponent`, `minimap_markers.json`).
- NPC desa: pengepul, pembuat alat, ibu warung, nelayan tua, kepala desa (`SKNPCCharacter`, `npc_village.json`), jadwal & dialog per jam. Sambungkan dialog terima tugas ke `Quests.StartQuest`; tangkapan yang cocok memperbarui progres dan memberi hadiah otomatis saat target tercapai.
- Pasar: harga harian & permintaan spesies (`SKMarketComponent`), pasar pagi 05.00–11.00.
- Crafting: bubu rotan/kawat, jala, pancing bambu, umpan, perangkap kepiting (`SKCraftingComponent`, `crafting_recipes.json`).
- Progresi: Anak Sungai → Tetua Sungai (`SKProgressionComponent`, `progression.json`).
