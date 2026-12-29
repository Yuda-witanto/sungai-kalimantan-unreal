#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SKTypesStage3.h"
#include "SKCharacterStatsComponent.generated.h"
/** Komponen karakter: stamina, lapar, berenang, beban, level/XP. */
UCLASS(ClassGroup=(SungaiKalimantan),meta=(BlueprintSpawnableComponent))
class SUNGAIKALIMANTAN_API USKCharacterStatsComponent:public UActorComponent{GENERATED_BODY() public:

 USKCharacterStatsComponent();
 virtual void TickComponent(float DeltaTime,ELevelTick TickType,FActorComponentTickFunction* ThisTickFunction) override;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) FSKCharacterStats Stats;
 UPROPERTY(BlueprintReadOnly) bool bNeedsEnabled=true;
 UPROPERTY(BlueprintReadOnly) bool bRestingAtDock=false;
 UFUNCTION(BlueprintCallable) void AddExperience(int32 XP);
 UFUNCTION(BlueprintCallable) bool ConsumeStamina(float Amount);
 UFUNCTION(BlueprintCallable) void TickSurvival(float DeltaSeconds,bool bSwimming);
 UFUNCTION(BlueprintPure) int32 XPForNextLevel() const;
 UFUNCTION(BlueprintCallable) bool LoadNeedsJson(const FString& Json);
 UFUNCTION(BlueprintCallable) bool EatMeal();
 UFUNCTION(BlueprintCallable) void SetRestingAtDock(bool bResting);
 UFUNCTION(BlueprintPure) bool CanPerformActivity() const;
private:
 float HungerLossPerMinute=0.15f;
 float StaminaRegenPerMinute=12.f;
 float StaminaLossPerMinuteSwimming=18.f;
 float MealHungerRestore=30.f;
 float MealStaminaRestore=20.f;
 float DockRestStaminaPerMinute=25.f;
 float MinimumHungerForActivity=5.f;
};
