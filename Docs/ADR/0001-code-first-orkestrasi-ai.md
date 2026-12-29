# ADR-0001: Code-First + orkestrasi 3 AI

Status: diterima (tahap 6, arsitektur Gemini).

Semua logika inti hidup di teks diffable (C++, HLSL, Python Editor Scripting, JSON Data, Markdown). Blueprint .uasset hanya thin wiring wrapper (mesh/material/animasi/UI). Gemini = arsitek/auditor, Copilot = executor repo, Muse = coding agent/auditor independen. Satu tugas satu branch/PR kecil; tidak ada AI menulis branch langsung tanpa kontrak spesifikasi yang sama. Tiap fungsi fisika/ekologi baru wajib unit test deterministik (Source/SungaiKalimantan/Tests/).
