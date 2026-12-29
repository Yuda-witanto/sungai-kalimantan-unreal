#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SKTypesExtra.h"
#include "SKQuestComponent.generated.h"
/** Quest desa: terima, progres tangkapan, klaim hadiah. */
UCLASS(Blueprintable) class SUNGAIKALIMANTAN_API USKQuestComponent : public UActorComponent
{ GENERATED_BODY() public:
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan") float ActivityFactor=1.f;
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan") void ActivateSystem();
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan") float GetActivityFactor() const {return ActivityFactor;}
};
