#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "SKBoatPawn.generated.h"
class UStaticMeshComponent; class USpringArmComponent; class UCameraComponent; class USKKlotokBuoyancyComponent;
/** Perahu klotok playable: mesh placeholder, kamera, buoyancy tahap 6. */
UCLASS(Blueprintable) class SUNGAIKALIMANTAN_API ASKBoatPawn:public APawn{GENERATED_BODY() public:
 ASKBoatPawn();
 UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="SungaiKalimantan") TObjectPtr<UStaticMeshComponent> Hull;
 UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="SungaiKalimantan") TObjectPtr<USpringArmComponent> CameraBoom;
 UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="SungaiKalimantan") TObjectPtr<UCameraComponent> FollowCamera;
 UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="SungaiKalimantan") TObjectPtr<USKKlotokBuoyancyComponent> Buoyancy;
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan") void SetThrottleSteer(float Throttle,float Steer);
};
