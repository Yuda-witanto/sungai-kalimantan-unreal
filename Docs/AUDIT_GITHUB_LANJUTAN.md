# Audit GitHub Lanjutan — Keamanan & Higiene (Issue #31)

## Temuan (30 Des 2026)
| Area | Temuan | Tindakan di PR ini |
|---|---|---|
| Security policy | belum ada/nonaktif | `SECURITY.md` |
| Private vulnerability reporting | nonaktif | rekomendasi Yuda aktifkan di Settings > Security |
| Dependabot alerts/updates | nonaktif | `.github/dependabot.yml` github-actions mingguan, maks 2 PR |
| Code scanning | belum setup | rekomendasi CodeQL default setup oleh Yuda |
| Secret scanning | nonaktif | rekomendasi Yuda aktifkan; `.gitignore` tutup `.env`/kunci/kredensial |
| Branch | 14 branch: main, PR #30, 12 copilot lama | tidak dihapus agen; Yuda hapus branch copilot lama setelah PR terkait dipastikan selesai |
| ZIP | `sungai-kalimantan-unreal-v10.zip` 294 KB di main | `.gitignore` `*.zip/*.7z/*.rar`; penghapusan ZIP lama lewat issue tersendiri |
| Issue/PR | 0 issue terbuka sebelum #31; PR #30 hijau menunggu merge Yuda | maks 2 paralel dipatuhi |

## Rekomendasi setting (hanya pemilik)
1. Settings > Security: aktifkan private vulnerability reporting, Dependabot alerts, secret scanning + push protection.
2. Code scanning: CodeQL default setup.
3. Branch protection `main`: wajib PR + checks hijau, larang force-push.
4. Hapus 12 branch `copilot/*` lama dan ZIP v10 lewat issue/PR tersendiri.

Tanpa klaim build/APK. Yuda yang merge.
