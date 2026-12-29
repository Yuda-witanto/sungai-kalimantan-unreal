#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SKTypesExtra.h"
#include "SKNetComponent.generated.h"
/** Menjala: lempar jala, radius, hasil banyak ikan kecil. */
UCLASS(Blueprintable) class SUNGAIKALIMANTAN_API USKNetComponent : public UActorComponent
{ GENERATED_BODY() public:
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan") float ActivityFactor=1.f;
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan") void ActivateSystem();
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan") float GetActivityFactor() const {return ActivityFactor;}
};
