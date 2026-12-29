# Tahap 7 — Siklus Mancing Playable End-to-End

Satu siklus penuh sekarang terhubung di C++ (belum ter-compile Unreal):

1. **Cast** — `USKFishingSessionComponent::BeginCast` menolak target di luar
   sungai (`USKRiverFlowFieldSubsystem::SampleRiver`).
2. **Drift** — umpan hanyut mengikuti `FlowVelocityCmPerSec`.
3. **Bite habitat** — delay dari bobot habitat, spesies dari
   `USKHabitatSpawnSubsystem::PickSpecies` (kedalaman/arus/kanopi/jam/hujan).
4. **Fight tension** — `USKLineTensionComponent` pegas teredam melawan
   tarikan ikan; reel sentuh (`SetReelInput`), senar putus di batas tension,
   ikan stamina turun sampai jarak < 1,2 m.
5. **Catch -> inventory** — `MakeCatch` katalog 10 spesies (cermin
   species.json) masuk `USKInventoryComponent`.
6. **Jual** — `SellAllAtMarket` memakai quote `USKMarketComponent`
   (demand per spesies + multiplier harian); UI `USKInventoryMarketWidget`
   daftar + total + tombol Jual Semua.
7. **Jala** — `USKNetComponent::ThrowNetAt` flow+habitat, arus >110 cm/s kosong.
8. **Bubu** — `USKBubuComponent` pasang/soak/collect, suitability tepian
   lumpur (kepiting bakau) vs lubuk (udang galah).
9. **Karakter/perahu** — `ASKPlayerController::ToggleBoat` possess
   `ASKBoatPawn` (buoyancy tahap 6) <-> `ASKPlayerCharacter`.
10. **Save/load** — `USKSaveManagerComponent` slot lokal: uang, inventaris,
    posisi, alat, waktu, lokasi bubu; versi save 7.
11. **Wiring** — komponen terpasang di `ASKPlayerCharacter`, tombol aksi
    utama merutekan alat, GameMode spawn HUD + panel inventaris/pasar.
12. **Test** — `Tests/SKFishingSessionTests.cpp` deterministik.

Belum: compile Unreal, map .umap, mesh/material/audio final, APK.
Build Development Editor di laptop Windows Lenovo (spek belum diketahui)
adalah gerbang berikutnya; perbaiki error compile dari log asli.
