"""Penempatan bioma prosedural berbasis d_bank (ADR-0002).

Logika murni (tanpa unreal) dapat diuji di Python biasa; fungsi
build_in_editor() hanya jalan di dalam Unreal Editor (Python API).
Deterministik: seed tetap -> layout sama di semua mesin.
"""
import json, math, pathlib, random

ROOT = pathlib.Path(__file__).resolve().parents[2]

def load_zones():
    return json.loads((ROOT / "Data/Biomes/biome_zones.json").read_text())["zones"]

def zone_for_d_bank(d_bank_m, zones=None):
    for z in (zones or load_zones()):
        if z["dBankMinM"] <= d_bank_m < z["dBankMaxM"]:
            return z
    return None

def phototropism_tilt_deg(d_bank_m, rng):
    """Pohon tepian condong ke ruang cahaya sungai; makin jauh, makin tegak."""
    if d_bank_m < 3 or d_bank_m > 18:
        return 0.0
    closeness = 1.0 - (d_bank_m - 3.0) / 15.0
    return round(4.0 + 10.0 * closeness * rng.random(), 2)  # 4..14 deg

def plan_placements(samples, seed=20261230):
    """samples: iterable (x_m, y_m, d_bank_m, slope_deg). -> daftar penempatan."""
    rng = random.Random(seed)
    zones = load_zones()
    out = []
    for x, y, d_bank, slope in samples:
        zone = zone_for_d_bank(d_bank, zones)
        if zone is None or slope > 38:
            continue
        for flora in zone["flora"]:
            # Probabilitas per sampel ~ densitas per 100 m2 (sampel = 10x10 m).
            if rng.random() * 100.0 < flora["densityPer100m2"]:
                out.append({
                    "species": flora["species"], "common": flora["common"],
                    "zone": zone["id"], "x_m": x, "y_m": y, "d_bank_m": d_bank,
                    "tilt_deg": phototropism_tilt_deg(d_bank, rng) if zone["id"] == "riparian" else 0.0,
                    "yaw_deg": round(rng.uniform(0, 360), 1),
                    "scale": round(rng.uniform(0.8, 1.25), 3),
                })
    return out

def build_in_editor():
    import unreal  # hanya ada di Unreal Editor
    unreal.log("SK PCG: buat PCG Graph dari Data/Biomes/biome_zones.json; "
               "penempatan mengikuti plan_placements() + d_bank dari spline sungai. "
               "Lihat Docs/PCG_ZONASI_DBANK.md.")

if __name__ == "__main__":
    demo = [(float(i), 0.0, float(d), 5.0) for i, d in enumerate(range(-2, 60, 2))]
    for p in plan_placements(demo):
        print(p)
