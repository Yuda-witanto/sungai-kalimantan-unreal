# Kebijakan Keamanan — Sungai Kalimantan

## Melaporkan kerentanan
Jangan buka issue publik untuk kerentanan/secret. Gunakan GitHub Security Advisories (private vulnerability reporting) bila aktif, atau hubungi pemilik repo secara privat. Jangan lampirkan API key/token/kata sandi dalam laporan.

## Aturan secret
- Dilarang commit API key, token, kata sandi, cookie, file kredensial, atau `.env`.
- OmniRoute/agy hanya server-side lewat dashboard/relay HTTPS; kunci tidak masuk repo/aplikasi Android dan tidak ditampilkan di log/PR.
- Secret yang terlanjur ter-commit dianggap bocor: rotasi dulu, lalu bersihkan history.

## Versi yang didukung
Branch `main` terbaru. Perbaikan keamanan lewat branch + PR kecil, checks hijau, pemilik yang merge.
