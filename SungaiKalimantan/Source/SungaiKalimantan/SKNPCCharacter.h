#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "SKTypesStage3.h"
#include "SKNPCCharacter.generated.h"
/** NPC desa sungai: jadwal harian, dialog, peran pasar/crafting/quest. */
UCLASS(Blueprintable) class SUNGAIKALIMANTAN_API ASKNPCCharacter:public ACharacter{GENERATED_BODY() public:
 ASKNPCCharacter();
 UPROPERTY(EditAnywhere,BlueprintReadWrite) FSKNPCRow Profile;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) float InteractionRadiusCm=350.f;
 UFUNCTION(BlueprintCallable) FText GreetingForHour(float Hour) const;
 UFUNCTION(BlueprintPure) bool IsMarketOpen(float Hour) const;};
