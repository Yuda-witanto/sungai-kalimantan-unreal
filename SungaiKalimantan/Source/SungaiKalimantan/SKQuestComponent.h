#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SKTypesExtra.h"
#include "SKQuestComponent.generated.h"

class UDataTable;
struct FSKCatchResult;

/** Village quests progress from catches and pay their reward on completion. */
UCLASS(Blueprintable, ClassGroup = (SungaiKalimantan), meta = (BlueprintSpawnableComponent))
class SUNGAIKALIMANTAN_API USKQuestComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category = "SungaiKalimantan|Quest")
    bool StartQuest(FName QuestId);

    UFUNCTION(BlueprintCallable, Category = "SungaiKalimantan|Quest")
    bool AbandonQuest(FName QuestId);

    UFUNCTION(BlueprintPure, Category = "SungaiKalimantan|Quest")
    TArray<FSKQuest> GetTrackedQuests() const { return TrackedQuests; }

    UFUNCTION()
    void HandleCatchAdded(const FSKCatchResult& Catch);

    void RestoreProgress(const TArray<FSKQuest>& SavedQuests,
        const TArray<FName>& SavedCompletedQuestIds);

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SungaiKalimantan|Quest")
    TObjectPtr<UDataTable> QuestTable;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SungaiKalimantan|Quest")
    int32 MaxActiveQuests = 3;

    UPROPERTY(BlueprintReadOnly, SaveGame, Category = "SungaiKalimantan|Quest")
    TArray<FSKQuest> TrackedQuests;

    UPROPERTY(BlueprintReadOnly, SaveGame, Category = "SungaiKalimantan|Quest")
    TArray<FName> CompletedQuestIds;

    DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnQuestUpdated, const FSKQuest&, Quest);
    UPROPERTY(BlueprintAssignable, Category = "SungaiKalimantan|Quest")
    FOnQuestUpdated OnQuestUpdated;

    DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnQuestCompleted, FName, QuestId, int32, RewardRupiah);
    UPROPERTY(BlueprintAssignable, Category = "SungaiKalimantan|Quest")
    FOnQuestCompleted OnQuestCompleted;
};
