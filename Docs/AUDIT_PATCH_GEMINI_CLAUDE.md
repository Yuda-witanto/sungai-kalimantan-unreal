# Patch Audit Gemini/Claude — Checklist

Aturan merge: PR ini disiapkan agen, **Yuda yang merge** (agen tidak merge sendiri).

- [x] **UCLASS**: `SKInventoryComponent.h` — forward declaration `USKMarketComponent` dipindah sebelum `UCLASS` (UHT mewajibkan UCLASS langsung sebelum class).
- [x] **Slot**: variabel lokal `Slot` (men-shadow `UWidget::Slot`) diganti `CanvasSlot` (HUD) dan `ButtonCanvasSlot` (widget pasar), termasuk guard null.
- [x] **Redeclare**: validator menolak class/definisi fungsi ganda; tidak ditemukan redeclare lain saat audit pencarian kode.
- [x] **Bind crash**: `AddDynamic` -> `AddUniqueDynamic`; `Bind` widget pasar guard `SellButton` null; tree tidak dibangun ulang tiap `NativeConstruct`.
- [x] **NativeOnInitialized**: HUD + widget pasar membangun WidgetTree sekali di `NativeOnInitialized` (+ `Super::`), `NativeConstruct` hanya `Super::` (+ `Refresh()` di pasar).
- [x] **Validator**: `Tools/validate_audit.py` baru, dijalankan dari `Tools/validate_project.py`; cek UCLASS/GENERATED_BODY/generated.h terakhir/Slot/AddDynamic/WidgetTree/redeclare.

Batasan jujur: belum compile Unreal di sini; klaim build/APK tidak dibuat. Verifikasi = checks PR + review Yuda sebelum merge.
