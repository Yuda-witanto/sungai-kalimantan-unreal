#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SKTypesExtra.h"
#include "SKFaunaAI.generated.h"
/** AI fauna: ikan berenang, burung, monyet, buaya waspada; state patrol/flee/feed. */
UCLASS(Blueprintable) class SUNGAIKALIMANTAN_API ASKFaunaAI : public AActor
{ GENERATED_BODY() public:
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan") float ActivityFactor=1.f;
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan") void ActivateSystem();
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan") float GetActivityFactor() const {return ActivityFactor;}
};
