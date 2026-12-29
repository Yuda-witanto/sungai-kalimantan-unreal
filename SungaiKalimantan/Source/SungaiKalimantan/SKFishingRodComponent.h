#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SKTypesExtra.h"
#include "SKFishingRodComponent.generated.h"
/** Pancing: cast, bite window, reel tension, line break. */
UCLASS(Blueprintable) class SUNGAIKALIMANTAN_API USKFishingRodComponent : public UActorComponent
{ GENERATED_BODY() public:
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan") float ActivityFactor=1.f;
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan") void ActivateSystem();
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan") float GetActivityFactor() const {return ActivityFactor;}
};
