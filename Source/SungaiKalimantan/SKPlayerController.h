#pragma once
#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "SKPlayerController.generated.h"
class ASKPlayerCharacter; class ASKBoatPawn;
/** Switching karakter <-> perahu klotok (tombol F / tombol sentuh naik-turun perahu). */
UCLASS() class SUNGAIKALIMANTAN_API ASKPlayerController:public APlayerController{GENERATED_BODY() public:
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan") bool ToggleBoat();
 void RefreshBoatUpgradeEffects();
 UPROPERTY(BlueprintReadOnly,Category="SungaiKalimantan") bool bOnBoat=false;
private:
 UPROPERTY() TObjectPtr<ASKPlayerCharacter> CharacterPawn;
 UPROPERTY() TObjectPtr<ASKBoatPawn> BoatPawn;
};
