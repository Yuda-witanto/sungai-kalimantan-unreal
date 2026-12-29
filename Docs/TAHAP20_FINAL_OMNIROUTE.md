# Tahap 20 — Final Masterpiece & Integrasi OmniRoute

Status per 30 Desember 2026: main berisi 56 commit, merge terakhir PR #23 Tahap 19. Issue #24 adalah fase final.

## Konten endgame
- Ekspedisi hulu sungai, tantangan konservasi, koleksi langka, reputasi maksimal, kosmetik perahu.
- Mode foto, jurnal eksplorasi, statistik lifetime, pencapaian final.
- Data terstruktur: `Content/Data/Endgame.json`.

## Integrasi OmniRoute lewat dashboard
Dashboard OmniRoute pemilik sudah terkonfigurasi dengan provider dan agy/Antigravity. Game TIDAK menyimpan API key.

Arsitektur aman:
1. Game Android memanggil relay backend milik pemilik melalui HTTPS (endpoint dapat dikonfigurasi, default nonaktif/opt-in).
2. Relay server-side menyimpan API key OmniRoute dan meneruskan permintaan OpenAI-compatible ke OmniRoute `/v1` dengan model/combo yang dapat dikonfigurasi (default `auto`).
3. Timeout, retry terbatas, cache, rate limit, dan validasi respons di relay/client.
4. Bila relay/OmniRoute tidak tersedia, game fallback penuh ke dialog, quest, dan event data-driven offline.
5. Jangan commit kunci, token, cookie, atau kredensial dashboard ke repo/aplikasi.

Konfigurasi contoh tanpa secret: `Config/OmniRoute.example.ini`.

## Keamanan & rilis
- Relay non-loopback wajib HTTPS; HTTP publik tidak diizinkan.
- Permission Android minimal; fitur AI opsional dan opt-in privasi.
- Jalankan validator repo dan checklist QA sebelum build UE 5.5 Android.
- Jangan mengklaim APK/compile berhasil sebelum benar-benar dijalankan di UE 5.5 + Android SDK/NDK.

## Changelog ringkas
Tahap 1-9 fondasi, 10 stabilisasi, 11 dunia/NPC/quest/ekonomi, 12 runtime data, 13 HUD/lokalisasi/aksesibilitas, 14 visual/performa, 15 memancing/crafting/konservasi, 16 agent OmniRoute, 17 Unreal build, 18 cerita/event/ending, 19 QA rilis, 20 endgame + integrasi OmniRoute.
