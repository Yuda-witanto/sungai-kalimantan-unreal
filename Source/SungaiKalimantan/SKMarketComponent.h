#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SKTypesStage3.h"
#include "SKMarketComponent.generated.h"
class USKInventoryComponent;

USTRUCT(BlueprintType)
struct FSKMarketItem
{
 GENERATED_BODY()
 UPROPERTY(EditAnywhere,BlueprintReadWrite) FName Id;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) int32 UnitPriceRupiah=0;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) int32 Stock=0;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) int32 MaxStock=0;
};

/** Pasar/pengepul: harga harian, permintaan spesies, jual selektif. */
UCLASS(ClassGroup=(SungaiKalimantan),meta=(BlueprintSpawnableComponent))
class SUNGAIKALIMANTAN_API USKMarketComponent:public UActorComponent{GENERATED_BODY() public:

 USKMarketComponent();
 UPROPERTY(EditAnywhere,BlueprintReadWrite) TMap<FName,float> DemandBySpecies;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Market") TMap<FName,FSKMarketItem> Catalog;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) float BaseMultiplier=1.f;
 UPROPERTY(BlueprintReadOnly,Category="Market") float EnvironmentalMultiplier=1.f;
 UPROPERTY(BlueprintReadOnly,Category="Market") float ConservationMultiplier=1.f;
 virtual void BeginPlay() override;
 UFUNCTION(BlueprintCallable) int32 QuoteCatch(const FSKCatchResult& C) const;
 UFUNCTION(BlueprintCallable) void AdvanceMarket(float Random01);
 UFUNCTION(BlueprintCallable,Category="Market") int32 QuoteItem(FName ItemId) const;
 bool IsMarketStateValid() const;
 UFUNCTION(BlueprintCallable,Category="Market") bool BuyItem(FName ItemId,int32 Quantity,USKInventoryComponent* Inventory);
 UFUNCTION(BlueprintCallable,Category="Market") bool SellItem(FName ItemId,int32 Quantity,USKInventoryComponent* Inventory);
 UFUNCTION(BlueprintCallable,Category="Market") void SetEnvironmentalConditions(float Rain01,float FlowSpeedCmPerSec);
 void RefreshEnvironmentalConditions();
 static float ComputeEnvironmentalMultiplier(float Rain01,float FlowSpeedCmPerSec);
 bool LoadCatalogJson(const FString& Json);
 TMap<FName,int32> GetStockState() const;
 bool CanRestoreStockState(const TMap<FName,int32>& State) const;
 void RestoreStockState(const TMap<FName,int32>& State);
 void ResetStockState();
private:
 TMap<FName,int32> InitialStock;
};
