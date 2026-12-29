#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SKTypes.h"
#include "SKInventoryComponent.generated.h"

/** Keranjang hasil tangkapan + uang pemain. */
UCLASS(ClassGroup = (SungaiKalimantan), meta = (BlueprintSpawnableComponent))
class USKMarketComponent;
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
    UFUNCTION(BlueprintCallable, Category = "SungaiKalimantan")
    int32 SellAllAtMarket(USKMarketComponent* Market);
    UFUNCTION(BlueprintCallable, Category = "SungaiKalimantan")
    void RestoreState(const TArray<FSKCatchResult>& InCatches, int32 InMoneyRupiah);

    UFUNCTION(BlueprintPure, Category = "SungaiKalimantan")
    int32 GetTotalValue() const;

    UPROPERTY(BlueprintReadOnly, Category = "SungaiKalimantan")
    TArray<FSKCatchResult> Catches;

    UPROPERTY(BlueprintReadOnly, Category = "SungaiKalimantan")
    int32 MoneyRupiah = 0;

    UPROPERTY(BlueprintReadOnly, Category = "SungaiKalimantan|Market")
    TMap<FName, int32> Goods;

    UFUNCTION(BlueprintCallable, Category = "SungaiKalimantan|Market")
    int32 GetGoodCount(FName ItemId) const { return Goods.FindRef(ItemId); }

    DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCatchAdded, const FSKCatchResult&, Catch);
    UPROPERTY(BlueprintAssignable, Category = "SungaiKalimantan")
    FOnCatchAdded OnCatchAdded;
};
