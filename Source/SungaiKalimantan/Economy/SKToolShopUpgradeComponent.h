#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"

#include "SKToolShopUpgradeComponent.generated.h"

USTRUCT(BlueprintType)
struct FSKBoatUpgradeEffects
{
 GENERATED_BODY()
 UPROPERTY(BlueprintReadOnly) float Speed=0.f;
 UPROPERTY(BlueprintReadOnly) float CurrentResistance=0.f;
 UPROPERTY(BlueprintReadOnly) float CapacityKg=0.f;
 UPROPERTY(BlueprintReadOnly) float Durability=0.f;
 UPROPERTY(BlueprintReadOnly) float FuelEfficiency=0.f;
 UPROPERTY(BlueprintReadOnly) float Light=0.f;
 UPROPERTY(BlueprintReadOnly) int32 NetCapacity=0;
};

USTRUCT()
struct FSKBoatUpgradeDefinition
{
 GENERATED_BODY()
 UPROPERTY() FName Id;
 UPROPERTY() FName Prerequisite;
 UPROPERTY() int32 BaseCost=0;
 UPROPERTY() FSKBoatUpgradeEffects PerLevel;
};

/** Toko alat, crafting lanjutan, upgrade pancing/jala/bubu/perahu. */
UCLASS(ClassGroup=(SungaiKalimantan),meta=(BlueprintSpawnableComponent))
class USKToolShopUpgradeComponent : public UActorComponent
{ GENERATED_BODY()
public:
 USKToolShopUpgradeComponent();

 UPROPERTY(BlueprintReadOnly) TMap<FName,int32> Levels;
 UPROPERTY(BlueprintReadOnly) TMap<FName,FSKBoatUpgradeDefinition> UpgradeDefinitions;
 UPROPERTY(BlueprintReadOnly) int32 MaxLevel=5;
 UFUNCTION(BlueprintCallable) int32 Price(FName Item) const;
 UFUNCTION(BlueprintPure) bool CanUpgrade(FName Item,int32 Rupiah) const;
 UFUNCTION(BlueprintCallable) bool Upgrade(FName Item,int32& Rupiah);
 UFUNCTION(BlueprintCallable) bool LoadUpgradeDataJson(const FString& Json);
 UFUNCTION(BlueprintPure) FSKBoatUpgradeEffects BoatEffects() const;

};
