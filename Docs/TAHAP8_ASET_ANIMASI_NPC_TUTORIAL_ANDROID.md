# Tahap 8 — aset prosedural, animasi, NPC/quest, tutorial, Android

- `Assets/SKProceduralMeshFactory`: mesh runtime meranti, nipah, rumah
  lanting, klotok, bubu, batu sungai (vertex color, collision, budget
  segitiga rendah). Pengganti terarah sebelum aset PBR final; material
  vertex-color dipasang di Blueprint/editor.
- `Animation/SKAnimStateComponent`: state karakter (idle/jalan/lari/
  berenang/cast/fight/jala/bubu/klotok/talk/craft) dan fauna
  (wander/forage/flee/swim/surface/fly/call) + blend/lean untuk AnimBP.
- `Narrative/SKDialogueQuestComponent`: 3 quest desa playable
  (baung malam, kepiting bakau, udang galah), dialog Indonesia,
  progres tangkapan, klaim rupiah/XP sekali saja.
- `System/SKTutorialComponent`: 10 langkah kontekstual, maju hanya
  oleh aksi nyata, bisa di-skip.
- `System/SKAndroidGraphicsSettings`: preset Low30/Balanced30/High60,
  rekomendasi otomatis dari frame time + suhu baterai, diterapkan via
  console variable (ScreenPercentage, MaxFPS, shadow, foliage, view
  distance, volumetric fog).
- `System/SKProfilingBudgetComponent`: budget 33,3 ms, 650 draw call,
  900 ribu segitiga, 650 MB tekstur; pelanggaran memberi saran spesifik.
- Data cermin: dialogue_quests/tutorial/graphics_profiles/
  profiling_budget JSON. Automation test tahap 8 di Tests/.

## Sinkronisasi PR Copilot
PR #1 (98 file) sudah merged ke main repo publik menurut laporan
browser parent. Sinkronisasi isi PR ke salinan lokal tahap 8 BELUM
dilakukan: clone repo publik terhalang pemeriksaan keamanan eksekusi
di lingkungan ini, jadi file PR tidak disalin/dijalankan. Tahap 8
dibangun di atas salinan lokal v7 (142 file). Parent perlu
menyelaraskan v8 dengan main hasil merge PR #1 sebelum menganggap
repo dan lokal identik.

APK belum dibuild, kode belum ter-compile Unreal.
