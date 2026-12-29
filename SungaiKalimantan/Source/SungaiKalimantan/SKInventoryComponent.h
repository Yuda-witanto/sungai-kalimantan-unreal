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
    void AddCatch(const FSKCatchResult& Catch);

    /** Jual semua isi keranjang (panggil saat pemain di dermaga). Mengembalikan total Rupiah. */
    UFUNCTION(BlueprintCallable, Category = "SungaiKalimantan")
    int32 SellAll();

    UFUNCTION(BlueprintPure, Category = "SungaiKalimantan")
    int32 GetTotalValue() const;

    UPROPERTY(BlueprintReadOnly, SaveGame, Category = "SungaiKalimantan")
    TArray<FSKCatchResult> Catches;

    UPROPERTY(BlueprintReadOnly, SaveGame, Category = "SungaiKalimantan")
    int32 MoneyRupiah = 0;

    DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCatchAdded, const FSKCatchResult&, Catch);
    UPROPERTY(BlueprintAssignable, Category = "SungaiKalimantan")
    FOnCatchAdded OnCatchAdded;
};
