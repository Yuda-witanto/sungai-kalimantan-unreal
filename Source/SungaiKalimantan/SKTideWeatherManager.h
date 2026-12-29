#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SKTypesExtra.h"
#include "SKTideWeatherManager.generated.h"
/** Cuaca + pasang surut + arus sungai, faktor aktivitas fauna. */
UCLASS(Blueprintable) class SUNGAIKALIMANTAN_API ASKTideWeatherManager : public AActor
{ GENERATED_BODY() public:
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan") float ActivityFactor=1.f;
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan") void ActivateSystem();
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan") float GetActivityFactor() const {return ActivityFactor;}
};
