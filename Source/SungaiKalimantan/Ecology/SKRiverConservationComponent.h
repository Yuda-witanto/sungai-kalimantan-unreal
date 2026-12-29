#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SKRiverConservationComponent.generated.h"

class USKCraftingComponent;

USTRUCT(BlueprintType)
struct FSKConservationRegionState
{
 GENERATED_BODY()
 UPROPERTY(BlueprintReadOnly) float WaterQuality=50.f;
 UPROPERTY(BlueprintReadOnly) int32 TrashRemaining=0;
 UPROPERTY(BlueprintReadOnly) int32 TreesPlanted=0;
};

USTRUCT()
struct FSKConservationActionDefinition
{
 GENERATED_BODY()
 UPROPERTY() FName Id;
 UPROPERTY() FName Item;
 UPROPERTY() int32 Cost=0;
 UPROPERTY() float QualityGain=0.f;
 UPROPERTY() int32 Reputation=0;
};

UCLASS(ClassGroup=(SungaiKalimantan),meta=(BlueprintSpawnableComponent))
class SUNGAIKALIMANTAN_API USKRiverConservationComponent:public UActorComponent
{
 GENERATED_BODY()
public:
 USKRiverConservationComponent();
 virtual void BeginPlay() override;

 UPROPERTY(BlueprintReadOnly) TMap<FName,FSKConservationRegionState> Regions;
 UPROPERTY(BlueprintReadOnly) TSet<FName> ActionEventIds;
 UPROPERTY(BlueprintReadOnly) int32 TrashCollected=0;
 UPROPERTY(BlueprintReadOnly) int32 TreesPlanted=0;

 UFUNCTION(BlueprintCallable) bool LoadConservationJson(const FString& Json);
 UFUNCTION(BlueprintCallable) bool CollectTrash(FName Region,FName EventId);
 UFUNCTION(BlueprintCallable) bool PlantMangrove(FName Region,FName EventId);
 UFUNCTION(BlueprintCallable) bool PlantTree(FName Region,FName EventId);
 UFUNCTION(BlueprintPure) float FishActivityMultiplier(FName Region) const;
 UFUNCTION(BlueprintPure) float FishPriceMultiplier(FName Region) const;
 UFUNCTION(BlueprintPure) float WaterQuality(FName Region) const;
 bool CanRestoreState(const TMap<FName,float>& Quality,const TMap<FName,int32>& Trash,
  const TMap<FName,int32>& Planted,const TSet<FName>& EventIds,int32 InTrashCollected,int32 InTreesPlanted) const;
 bool RestoreState(const TMap<FName,float>& Quality,const TMap<FName,int32>& Trash,
  const TMap<FName,int32>& Planted,const TSet<FName>& EventIds,int32 InTrashCollected,int32 InTreesPlanted);
 void ExportState(TMap<FName,float>& Quality,TMap<FName,int32>& Trash,
  TMap<FName,int32>& Planted,TSet<FName>& EventIds,int32& OutTrashCollected,int32& OutTreesPlanted) const;

 DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnConservationAction,FName,Region,FName,ActionId);
 UPROPERTY(BlueprintAssignable) FOnConservationAction OnConservationAction;
private:
 UPROPERTY() TMap<FName,FSKConservationActionDefinition> Actions;
 float FishActivityMin=0.75f;
 float FishActivityMax=1.25f;
 float FishPriceBonusMax=0.15f;
 bool ApplyAction(FName Region,FName EventId,FName ActionId);
};
