#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SKTypes.h"
#include "SKInventoryComponent.generated.h"

/** Keranjang hasil tangkapan + uang pemain. */
UCLASS(ClassGroup = (SungaiKalimantan), meta = (BlueprintSpawnableComponent))
class SUNGAIKALIMANTAN_API USKInventoryComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    USKInventoryComponent();

    UFUNCTION(BlueprintCallable, Category = "SungaiKalimantan")
    bool AddCatch(const FSKCatchResult& Catch);

    UFUNCTION(BlueprintCallable, Category = "SungaiKalimantan")
    bool AddCatches(const TArray<FSKCatchResult>& NewCatches);

    UFUNCTION(BlueprintPure, Category = "SungaiKalimantan")
    bool CanAddCatches(const TArray<FSKCatchResult>& NewCatches) const;

    /** Jual semua isi keranjang (panggil saat pemain di dermaga). Mengembalikan total Rupiah. */
    UFUNCTION(BlueprintCallable, Category = "SungaiKalimantan")
    int32 SellAll();

    UFUNCTION(BlueprintPure, Category = "SungaiKalimantan")
    int32 GetTotalValue() const;

    UFUNCTION(BlueprintPure, Category = "SungaiKalimantan")
    float GetTotalWeightKg() const;

    UPROPERTY(BlueprintReadOnly, SaveGame, Category = "SungaiKalimantan")
    TArray<FSKCatchResult> Catches;

    UPROPERTY(BlueprintReadOnly, SaveGame, Category = "SungaiKalimantan")
    int32 MoneyRupiah = 0;

    DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCatchAdded, const FSKCatchResult&, Catch);
    UPROPERTY(BlueprintAssignable, Category = "SungaiKalimantan")
    FOnCatchAdded OnCatchAdded;

    DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnCarryCapacityReached);
    UPROPERTY(BlueprintAssignable, Category = "SungaiKalimantan")
    FOnCarryCapacityReached OnCarryCapacityReached;
};
