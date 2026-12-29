#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SKTypes.h"
#include "SKNetComponent.generated.h"
class USKInventoryComponent;
/** Menjala terintegrasi flow field + habitat: arus terlalu kuat mengurangi hasil. */
UCLASS(ClassGroup=(SungaiKalimantan),meta=(BlueprintSpawnableComponent))
class SUNGAIKALIMANTAN_API USKNetComponent:public UActorComponent{GENERATED_BODY() public:
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan") float NetRadiusCm=450.f;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan") float TimeOfDayHours=7.f;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan") int32 BonusCatchCapacity=0;
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan") TArray<FSKCatchResult> ThrowNetAt(const FVector& TargetCm,USKInventoryComponent* Inventory,int32 Seed);
 static int32 NetCatchCount(float DepthCm,float FlowCmPerSec,float HabitatWeight);
};
