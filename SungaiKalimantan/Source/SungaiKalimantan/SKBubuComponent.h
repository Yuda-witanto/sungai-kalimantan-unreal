#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SKTypesExtra.h"
#include "SKBubuComponent.generated.h"
/** Bubu: pasang, tunggu, panen udang/kepiting, umpan, daya tahan. */
UCLASS(Blueprintable) class SUNGAIKALIMANTAN_API USKBubuComponent : public UActorComponent
{ GENERATED_BODY() public:
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan") float ActivityFactor=1.f;
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan") void ActivateSystem();
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan") float GetActivityFactor() const {return ActivityFactor;}
};
