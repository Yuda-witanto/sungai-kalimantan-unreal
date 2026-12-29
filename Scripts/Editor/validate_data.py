"""Validasi JSON Data/ + Content/Data/ tanpa Unreal (CI & lokal)."""
import json, pathlib, sys
ROOT = pathlib.Path(__file__).resolve().parents[2]
errs = []
for base in (ROOT / "Data", ROOT / "Content/Data"):
    for f in sorted(base.rglob("*.json")):
        try:
            json.loads(f.read_text()); print("JSON OK", f.relative_to(ROOT))
        except Exception as e:
            errs.append(f"{f}: {e}")
print("ERROR:", errs if errs else "tidak ada")
sys.exit(1 if errs else 0)
