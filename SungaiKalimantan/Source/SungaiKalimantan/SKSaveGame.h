#pragma once
#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "SKTypesExtra.h"
#include "SKTypesStage3.h"
#include "SKSaveGame.generated.h"

/** Persistent player data stored in the platform's local save slot. */
UCLASS(Blueprintable)
class SUNGAIKALIMANTAN_API USKSaveGame : public USaveGame
{
    GENERATED_BODY()

public:
    UPROPERTY(SaveGame, BlueprintReadWrite, Category = "SungaiKalimantan")
    float ActivityFactor = 1.f;

    UPROPERTY(SaveGame, BlueprintReadWrite, Category = "SungaiKalimantan")
    FTransform PlayerTransform = FTransform::Identity;

    UPROPERTY(SaveGame, BlueprintReadWrite, Category = "SungaiKalimantan")
    bool bHasPlayerTransform = false;

    UPROPERTY(SaveGame, BlueprintReadWrite, Category = "SungaiKalimantan")
    TArray<FSKCatchResult> Catches;

    UPROPERTY(SaveGame, BlueprintReadWrite, Category = "SungaiKalimantan")
    int32 MoneyRupiah = 0;

    UPROPERTY(SaveGame, BlueprintReadWrite, Category = "SungaiKalimantan")
    TArray<FSKQuest> TrackedQuests;

    UPROPERTY(SaveGame, BlueprintReadWrite, Category = "SungaiKalimantan")
    TArray<FName> CompletedQuestIds;

    UPROPERTY(SaveGame, BlueprintReadWrite, Category = "SungaiKalimantan")
    FSKCharacterStats CharacterStats;

    UFUNCTION(BlueprintCallable, Category = "SungaiKalimantan")
    void ActivateSystem();

    UFUNCTION(BlueprintCallable, Category = "SungaiKalimantan")
    float GetActivityFactor() const { return ActivityFactor; }
};
