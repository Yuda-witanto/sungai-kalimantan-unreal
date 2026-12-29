# Sungai Kalimantan — Game Android Unreal Engine

Game open-world bertema sungai dan hutan Kalimantan, dengan memancing,
menjala, memasang bubu, eksplorasi, serta kehidupan desa.

## Proyek

Sumber Unreal Engine 5.4 tersedia langsung di [`SungaiKalimantan/`](SungaiKalimantan/);
buka `SungaiKalimantan/SungaiKalimantan.uproject` dengan Unreal Editor.
Arsip proyek tersedia sebagai `sungai-kalimantan-unreal-v3.zip`.
Panduan build Android dan kebutuhan aset ada di `SungaiKalimantan/Docs/`.

Progres pemain kini dapat disimpan ke slot lokal perangkat (posisi, uang, dan
hasil tangkapan) lewat fungsi Blueprint `SaveProgress`; data dimuat saat
karakter mulai. Tidak ada sinkronisasi cloud.

**Status jujur:** belum ada APK yang dibuild atau diverifikasi. Build Android
membutuhkan Unreal Engine 5.4, Android SDK/NDK, dan JDK yang sesuai; ikuti
`SungaiKalimantan/Docs/BUILD_ANDROID.md`.

## Arah pengembangan

- Bangun vertical slice berkualitas: sungai, kampung, tiga alat tangkap,
  spesies lokal, dan audio lingkungan.
- Tambahkan visual realistis secara bertahap dengan perhatian pada performa
  dan panas perangkat Android.
- Hormati ekosistem: satwa dilindungi tampil sebagai fauna ambient, bukan target.
