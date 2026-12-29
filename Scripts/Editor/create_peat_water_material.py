"""Buat material air gambut di editor dari Shaders/PeatWater.ush (ADR-0002).
Jalankan dari Unreal Editor: Tools > Execute Python Script.
Di luar editor file ini hanya mencetak instruksi (tidak mengarang aset)."""
try:
    import unreal
except ImportError:
    unreal = None

def main():
    if unreal is None:
        print("Jalankan di Unreal Editor. Spec: Docs/AIR_GAMBUT_BEER_LAMBERT.md, "
              "HLSL: Shaders/PeatWater.ush")
        return
    unreal.log("SK: buat Material M_PeatWater, Custom node memanggil "
               "PeatWaterColor(Riverbed, DepthM, Foam). Detail: Docs/AIR_GAMBUT_BEER_LAMBERT.md")

if __name__ == "__main__":
    main()
