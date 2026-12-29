#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SKTypesStage3.h"
#include "SKCharacterStatsComponent.generated.h"
/** Komponen karakter: stamina, lapar, berenang, beban, level/XP. */
UCLASS(ClassGroup=(SungaiKalimantan),meta=(BlueprintSpawnableComponent))
class SUNGAIKALIMANTAN_API USKCharacterStatsComponent:public UActorComponent{GENERATED_BODY() public:

 UPROPERTY(EditAnywhere,BlueprintReadWrite) FSKCharacterStats Stats;
 UFUNCTION(BlueprintCallable) void AddExperience(int32 XP);
 UFUNCTION(BlueprintCallable) bool ConsumeStamina(float Amount);
 UFUNCTION(BlueprintCallable) void TickSurvival(float DeltaSeconds,bool bSwimming);
 UFUNCTION(BlueprintPure) int32 XPForNextLevel() const;
};
