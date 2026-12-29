#include "SKQuestComponent.h"
#include "SKInventoryComponent.h"

bool USKQuestComponent::StartQuest(FName QuestId)
{
    if (!QuestTable)
    {
        UE_LOG(LogTemp, Error, TEXT("Cannot start quest '%s': no quest table is assigned."), *QuestId.ToString());
        return false;
    }

    if (QuestId.IsNone() || CompletedQuestIds.Contains(QuestId) ||
        TrackedQuests.ContainsByPredicate([QuestId](const FSKQuest& Quest)
        {
            return Quest.Id == QuestId;
        }))
    {
        return false;
    }

    const int32 ActiveCount = TrackedQuests.FilterByPredicate([](const FSKQuest& Quest)
    {
        return Quest.State == ESKQuestState::Aktif;
    }).Num();
    if (ActiveCount >= FMath::Max(1, MaxActiveQuests))
    {
        return false;
    }

    const FSKQuest* Definition = QuestTable->FindRow<FSKQuest>(
        QuestId, TEXT("USKQuestComponent::StartQuest"), false);
    if (!Definition || Definition->TargetSpecies.IsNone() ||
        Definition->RequiredCount <= 0 || Definition->RewardRupiah < 0)
    {
        UE_LOG(LogTemp, Warning, TEXT("Quest '%s' is missing or has invalid data."), *QuestId.ToString());
        return false;
    }

    FSKQuest Quest = *Definition;
    Quest.Id = QuestId;
    Quest.Progress = 0;
    Quest.State = ESKQuestState::Aktif;
    TrackedQuests.Add(Quest);
    OnQuestUpdated.Broadcast(Quest);
    return true;
}

bool USKQuestComponent::AbandonQuest(FName QuestId)
{
    const int32 Index = TrackedQuests.IndexOfByPredicate([QuestId](const FSKQuest& Quest)
    {
        return Quest.Id == QuestId && Quest.State == ESKQuestState::Aktif;
    });
    if (Index == INDEX_NONE)
    {
        return false;
    }

    FSKQuest AbandonedQuest = TrackedQuests[Index];
    AbandonedQuest.State = ESKQuestState::Gagal;
    TrackedQuests.RemoveAt(Index);
    OnQuestUpdated.Broadcast(AbandonedQuest);
    return true;
}

void USKQuestComponent::HandleCatchAdded(const FSKCatchResult& Catch)
{
    AActor* Owner = GetOwner();
    if (!Owner)
    {
        UE_LOG(LogTemp, Error, TEXT("Cannot progress quests without an owning actor."));
        return;
    }

    USKInventoryComponent* Inventory = Owner->FindComponentByClass<USKInventoryComponent>();
    for (FSKQuest& Quest : TrackedQuests)
    {
        if (Quest.State != ESKQuestState::Aktif || Quest.TargetSpecies != Catch.SpeciesId)
        {
            continue;
        }

        const int32 NewProgress = Quest.Progress >= Quest.RequiredCount
            ? Quest.RequiredCount
            : Quest.Progress + 1;
        const bool bCompletesQuest = NewProgress >= Quest.RequiredCount;
        if (bCompletesQuest && !Inventory)
        {
            UE_LOG(LogTemp, Error, TEXT("Cannot complete quest '%s': owner has no inventory component."),
                *Quest.Id.ToString());
            continue;
        }

        Quest.Progress = NewProgress;
        if (bCompletesQuest)
        {
            Quest.State = ESKQuestState::Selesai;
            CompletedQuestIds.AddUnique(Quest.Id);
            const int64 NewBalance = static_cast<int64>(Inventory->MoneyRupiah) +
                Quest.RewardRupiah;
            Inventory->MoneyRupiah = static_cast<int32>(
                FMath::Min<int64>(NewBalance, MAX_int32));
            OnQuestCompleted.Broadcast(Quest.Id, Quest.RewardRupiah);
        }
        OnQuestUpdated.Broadcast(Quest);
    }
}

void USKQuestComponent::RestoreProgress(const TArray<FSKQuest>& SavedQuests,
    const TArray<FName>& SavedCompletedQuestIds)
{
    TrackedQuests = SavedQuests;
    CompletedQuestIds = SavedCompletedQuestIds;
    for (const FSKQuest& Quest : TrackedQuests)
    {
        OnQuestUpdated.Broadcast(Quest);
    }
}
