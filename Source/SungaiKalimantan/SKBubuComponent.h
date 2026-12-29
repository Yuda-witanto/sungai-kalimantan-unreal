#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SKTypes.h"
#include "SKBubuComponent.generated.h"
class USKInventoryComponent;
USTRUCT(BlueprintType) struct FSKPlacedBubu{GENERATED_BODY()
 UPROPERTY(BlueprintReadOnly) FVector LocationCm=FVector::ZeroVector;
 UPROPERTY(BlueprintReadOnly) float SoakSeconds=0.f;
 UPROPERTY(BlueprintReadOnly) float DepthCm=0.f;
 UPROPERTY(BlueprintReadOnly) float DistanceToBankCm=0.f;};
/** Bubu terintegrasi flow field: tepian lumpur/bakau terbaik untuk kepiting, lubuk untuk udang galah. */
UCLASS(ClassGroup=(SungaiKalimantan),meta=(BlueprintSpawnableComponent))
class SUNGAIKALIMANTAN_API USKBubuComponent:public UActorComponent{GENERATED_BODY() public:
 USKBubuComponent();
 virtual void TickComponent(float DeltaTime,ELevelTick TickType,FActorComponentTickFunction* ThisTickFunction) override;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan") int32 MaxBubu=5;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan") float MatureSeconds=60.f;
 UPROPERTY(BlueprintReadOnly,Category="SungaiKalimantan") TArray<FSKPlacedBubu> Placed;
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan") bool PlaceBubuAt(const FVector& TargetCm);
 bool CanRestorePlaced(const TArray<FSKPlacedBubu>& Saved) const;
 bool RestorePlaced(const TArray<FSKPlacedBubu>& Saved);
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan") TArray<FSKCatchResult> CollectNearest(const FVector& PlayerCm,USKInventoryComponent* Inventory,int32 Seed);
 static float BubuSuitability(float DepthCm,float DistanceToBankCm,float FlowCmPerSec);
};
