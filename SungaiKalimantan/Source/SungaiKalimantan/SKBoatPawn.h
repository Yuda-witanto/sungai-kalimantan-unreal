#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "SKTypesExtra.h"
#include "SKBoatPawn.generated.h"
/** Perahu klotok: throttle, kemudi, buoyancy sederhana, kamera. */
UCLASS(Blueprintable) class SUNGAIKALIMANTAN_API ASKBoatPawn : public APawn
{ GENERATED_BODY() public:
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan") float ActivityFactor=1.f;
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan") void ActivateSystem();
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan") float GetActivityFactor() const {return ActivityFactor;}
};
