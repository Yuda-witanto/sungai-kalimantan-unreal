# ADR-0005: Scalability gate Android + laptop dev

Status: diterima (tahap 6, arsitektur Gemini).

Target Android (OPPO Reno6 kelas menengah) dan laptop Windows Lenovo (spek GPU/RAM/SSD belum diketahui — jangan kalibrasi Nanite/Lumen sebelum spek ada). Baseline: TSR + Software Lumen, kabut sungai volumetrik lokal pagi, waspada overdraw daun alpha-masked, ISM/HLOD, cull vegetasi. Profil Low/Mid laptop dan High Hardware RT disiapkan terpisah; ukur frame time sebelum memperluas peta. Codespaces tidak dipakai untuk Unreal Editor/compile berat.
