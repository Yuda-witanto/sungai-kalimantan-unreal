#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SKTypesExtra.h"
#include "SKAudioManager.generated.h"
/** Audio manager hutan/sungai: layer ambience, hujan, burung, serangga, katak, perahu. */
UCLASS(Blueprintable) class SUNGAIKALIMANTAN_API ASKAudioManager : public AActor
{ GENERATED_BODY() public:
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan") float ActivityFactor=1.f;
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan") void ActivateSystem();
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan") float GetActivityFactor() const {return ActivityFactor;}
};
