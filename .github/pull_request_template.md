## Ringkasan

- Tahap/issue:
- Perubahan:

## Checklist merge aman

- [ ] PR hanya menangani satu tugas dan tidak menghapus fitur yang ada.
- [ ] Tidak ada secret, ZIP, `.uasset`/`.umap`, APK/AAB, binary, atau asset besar baru.
- [ ] Save checksum/migrasi/kompatibilitas dipertahankan atau diuji bila tersentuh.
- [ ] Data-driven contracts dan localization IDs `id`/`en` dipertahankan bila relevan.
- [ ] Performa Android dan batasan toolchain disebutkan bila relevan.
- [ ] `python3 Tools/validate_project.py` — hasil:
- [ ] `python3 Scripts/Editor/validate_data.py` — hasil:
- [ ] `python3 Tools/validate_agent_config.py` — hasil:
- [ ] Test/build tambahan — hasil atau alasan dilewati:
- [ ] Klaim Unreal build/APK didukung log nyata (jangan centang bila tidak dijalankan).

## Catatan reviewer

<!-- Tautkan bukti, batasan, dan hal yang perlu diperiksa reviewer. -->
