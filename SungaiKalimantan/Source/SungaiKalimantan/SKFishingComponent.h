#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SKTypes.h"
#include "SKFishingComponent.generated.h"

class ASKBubuTrap;
class USKCharacterStatsComponent;

/** State machine mancing / menjala / memasang bubu.
 *  Alur pancing: Idle -> Casting -> Waiting -> Bite (jendela reaksi) -> Reeling (minigame jarum) -> Idle.
 */
UCLASS(ClassGroup = (SungaiKalimantan), meta = (BlueprintSpawnableComponent))
class USKFishingComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    USKFishingComponent();
    virtual void TickComponent(float DeltaTime, ELevelTick TickType,
        FActorComponentTickFunction* ThisTickFunction) override;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SungaiKalimantan")
    TObjectPtr<UDataTable> SpeciesTable;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SungaiKalimantan")
    TSubclassOf<ASKBubuTrap> BubuTrapClass;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SungaiKalimantan")
    int32 MaxTraps = 3;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SungaiKalimantan|Stamina")
    float RodActionStaminaCost = 2.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SungaiKalimantan|Stamina")
    float ReelStaminaCost = 1.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SungaiKalimantan|Stamina")
    float NetActionStaminaCost = 5.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SungaiKalimantan|Stamina")
    float TrapPlacementStaminaCost = 3.f;

    UPROPERTY(BlueprintReadOnly, Category = "SungaiKalimantan")
    ESKTool CurrentTool = ESKTool::Pancing;

    UFUNCTION(BlueprintCallable, Category = "SungaiKalimantan")
    void SetTool(ESKTool NewTool);

    /** Tombol aksi utama (sentuh / Spasi). Perilaku tergantung state. */
    UFUNCTION(BlueprintCallable, Category = "SungaiKalimantan")
    void PrimaryAction();

    /** Undi satu tangkapan dari tabel spesies sesuai alat. Dipakai juga oleh bubu. */
    UFUNCTION(BlueprintCallable, Category = "SungaiKalimantan")
    static FSKCatchResult RollCatch(UDataTable* Table, ESKTool Tool);

    /** Faktor aktivitas ikan dari jam & cuaca (fajar/senja/hujan lebih aktif). */
    UPROPERTY(BlueprintReadWrite, Category = "SungaiKalimantan")
    float ActivityFactor = 1.f;

    DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnBite);
    UPROPERTY(BlueprintAssignable, Category = "SungaiKalimantan") FOnBite OnBite;

    DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCaught, const TArray<FSKCatchResult>&, Catches);
    UPROPERTY(BlueprintAssignable, Category = "SungaiKalimantan") FOnCaught OnCaught;

    DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnEscaped, const FSKCatchResult&, Catch);
    UPROPERTY(BlueprintAssignable, Category = "SungaiKalimantan") FOnEscaped OnEscaped;

private:
    enum class EState : uint8 { Idle, Casting, Waiting, Bite, Reeling, Netting };
    EState State = EState::Idle;
    float StateTimer = 0.f;
    float ReelPosition = 0.f;
    float ReelDirection = 1.f;
    float ReelSpeed = 1.4f;
    FSKCatchResult PendingCatch;
    TArray<TWeakObjectPtr<ASKBubuTrap>> ActiveTraps;

    FVector AimPoint(float Distance) const;
    bool IsWaterAt(const FVector& Point) const;
    bool ConsumeOwnerStamina(float Amount) const;
    void FinishReeling();
};
