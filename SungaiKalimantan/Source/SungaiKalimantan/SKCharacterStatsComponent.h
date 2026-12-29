#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SKTypesStage3.h"
#include "SKCharacterStatsComponent.generated.h"

/** Komponen karakter: stamina, lapar, berenang, beban, level/XP. */
UCLASS(ClassGroup = (SungaiKalimantan), meta = (BlueprintSpawnableComponent))
class SUNGAIKALIMANTAN_API USKCharacterStatsComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    USKCharacterStatsComponent();
    virtual void TickComponent(float DeltaTime, ELevelTick TickType,
        FActorComponentTickFunction* ThisTickFunction) override;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SungaiKalimantan|Stats")
    FSKCharacterStats Stats;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SungaiKalimantan|Stats")
    int32 MaxLevel = 6;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SungaiKalimantan|Stats")
    float HungerDrainPerSecond = 0.01f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SungaiKalimantan|Stats")
    float StaminaRecoveryPerSecond = 0.8f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SungaiKalimantan|Stats")
    float SwimStaminaDrainPerSecond = 1.2f;

    UFUNCTION(BlueprintCallable, Category = "SungaiKalimantan|Stats")
    void AddExperience(int32 XP);

    UFUNCTION(BlueprintCallable, Category = "SungaiKalimantan|Stats")
    bool ConsumeStamina(float Amount);

    UFUNCTION(BlueprintCallable, Category = "SungaiKalimantan|Stats")
    void SetSwimming(bool bSwimming);

    UFUNCTION(BlueprintCallable, Category = "SungaiKalimantan|Stats")
    void TickSurvival(float DeltaSeconds, bool bSwimming);

    UFUNCTION(BlueprintCallable, Category = "SungaiKalimantan|Stats")
    void RestoreStats(const FSKCharacterStats& SavedStats);

    UFUNCTION(BlueprintCallable, Category = "SungaiKalimantan|Stats")
    void GrantCatchExperience(const FSKCatchResult& Catch);

    UFUNCTION(BlueprintPure, Category = "SungaiKalimantan|Stats")
    int32 XPForNextLevel() const;

    DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLevelChanged, int32, NewLevel);
    UPROPERTY(BlueprintAssignable, Category = "SungaiKalimantan|Stats")
    FOnLevelChanged OnLevelChanged;

    DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnStaminaExhausted);
    UPROPERTY(BlueprintAssignable, Category = "SungaiKalimantan|Stats")
    FOnStaminaExhausted OnStaminaExhausted;

private:
    bool bIsSwimming = false;
    void ClampStats();
};
