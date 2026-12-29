#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SKTypesExtra.h"
#include "SKAudioManager.generated.h"
/** Audio manager hutan/sungai: layer ambience, hujan, burung, serangga, katak, perahu. */
UCLASS(Blueprintable) class SUNGAIKALIMANTAN_API ASKAudioManager : public AActor
{ GENERATED_BODY() public:
 virtual void BeginPlay() override;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan") float ActivityFactor=1.f;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Audio|Mix") float MasterVolume=1.f;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Audio|Mix") float AmbienceVolume=0.8f;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Audio|Mix") float SFXVolume=1.f;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Audio|Mix") float DialogueVolume=1.f;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Audio|Mix") float DialogueDuckDepth=0.35f;
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan") void ActivateSystem();
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan") float GetActivityFactor() const {return ActivityFactor;}
 UFUNCTION(BlueprintCallable,Category="Audio|Mix") void SetMix(float Master,float Ambience,float SFX,float Dialogue);
 UFUNCTION(BlueprintPure,Category="Audio|Mix") float GetBusVolume(FName Bus) const;
 UFUNCTION(BlueprintPure,Category="Audio|Mix") float GetDialogueDuckMultiplier() const;
 UFUNCTION(BlueprintCallable,Category="Audio|Mix") void SetDialogActive(bool bActive) { bDialogActive=bActive; }
 UFUNCTION(BlueprintCallable,Category="Audio|Mix") bool LoadMix();
 UFUNCTION(BlueprintCallable,Category="Audio|Mix") bool SaveMix() const;
private:
 bool bDialogActive=false;
};
