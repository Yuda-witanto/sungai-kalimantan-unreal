#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SKStoryWorldComponent.generated.h"

USTRUCT()
struct FSKStoryWorldSaveState
{
	GENERATED_BODY()

	UPROPERTY() FName CurrentNodeId;
	UPROPERTY() TSet<FName> CompletedNodeIds;
	UPROPERTY() TMap<FName, int32> ChoiceCounts;
	UPROPERTY() TSet<FName> StoryFlags;
	UPROPERTY() TSet<FName> JournalEntryIds;
	UPROPERTY() TSet<FName> MemoryIds;
	UPROPERTY() TSet<FName> CompletedWorldEventIds;
	UPROPERTY() FName EndingId;
	UPROPERTY() int32 ReputationScore = 0;
	UPROPERTY() int32 ConservationScore = 0;
	UPROPERTY() int32 EconomyScore = 0;
	UPROPERTY() int32 CompletedQuestCount = 0;
	UPROPERTY() int32 NewGamePlusCount = 0;
};

UCLASS(ClassGroup=(SungaiKalimantan), meta=(BlueprintSpawnableComponent))
class SUNGAIKALIMANTAN_API USKStoryWorldComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	USKStoryWorldComponent();
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category="SungaiKalimantan|Story")
	bool LoadStoryWorldJson(const FString& Json);
	UFUNCTION(BlueprintCallable, Category="SungaiKalimantan|Story")
	bool ChooseStoryOption(FName OptionId);
	UFUNCTION(BlueprintPure, Category="SungaiKalimantan|Story")
	FName GetCurrentStoryNode() const { return CurrentNodeId; }
	UFUNCTION(BlueprintPure, Category="SungaiKalimantan|Story")
	FText GetCurrentStoryText() const;
	UFUNCTION(BlueprintPure, Category="SungaiKalimantan|Story")
	TArray<FName> GetCurrentStoryOptions() const;
	UFUNCTION(BlueprintPure, Category="SungaiKalimantan|Story")
	FText GetStoryOptionText(FName OptionId) const;
	UFUNCTION(BlueprintPure, Category="SungaiKalimantan|Story")
	int32 GetChoiceCount(FName OptionId) const { return ChoiceCounts.FindRef(OptionId); }
	UFUNCTION(BlueprintCallable, Category="SungaiKalimantan|Story")
	TArray<FName> GetJournalEntries() const;
	UFUNCTION(BlueprintCallable, Category="SungaiKalimantan|Story")
	TArray<FName> GetMemoryGallery() const;
	UFUNCTION(BlueprintCallable, Category="SungaiKalimantan|WorldEvents")
	TArray<FName> GetActiveWorldEvents(int32 WorldDay, int32 MinuteOfDay, FName Region,
		float Rain01, int32 ConservationScore) const;
	UFUNCTION(BlueprintCallable, Category="SungaiKalimantan|WorldEvents")
	bool RecordWorldEvent(FName EventId);
	UFUNCTION(BlueprintPure, Category="SungaiKalimantan|WorldEvents")
	FText GetWorldEventTitle(FName EventId) const;
	UFUNCTION(BlueprintPure, Category="SungaiKalimantan|WorldEvents")
	FText GetWorldEventDescription(FName EventId) const;
	UFUNCTION(BlueprintCallable, Category="SungaiKalimantan|Story")
	FName ResolveEnding();
	UFUNCTION(BlueprintPure, Category="SungaiKalimantan|Story")
	FText GetEndingTitle() const;
	UFUNCTION(BlueprintPure, Category="SungaiKalimantan|Story")
	FText GetEndingEpilogue() const;
	UFUNCTION(BlueprintCallable, Category="SungaiKalimantan|Story")
	void RecordQuestCompleted();
	UFUNCTION(BlueprintCallable, Category="SungaiKalimantan|Story")
	void StartNewGamePlus();

	void ExportSaveState(FSKStoryWorldSaveState& OutState) const;
	bool CanRestoreSaveState(const FSKStoryWorldSaveState& State) const;
	bool RestoreSaveState(const FSKStoryWorldSaveState& State);
	void ResetSaveState();

private:
	struct FStoryChoice
	{
		FName Id;
		FName TextId;
		FName NextNodeId;
		FName Flag;
		int32 ReputationDelta = 0;
		int32 ConservationDelta = 0;
		int32 EconomyDelta = 0;
		int32 MoneyDelta = 0;
	};

	struct FStoryNode
	{
		FName Id;
		FName TextId;
		FName JournalId;
		FName MemoryId;
		FName ReputationVillage = TEXT("KampungLanting");
		int32 Chapter = 0;
		bool bTerminal = false;
		TArray<FStoryChoice> Choices;
	};

	struct FWorldEventDefinition
	{
		FName Id;
		FName Region;
		FName TitleId;
		FName DescriptionId;
		FName JournalId;
		FName MemoryId;
		FName RequiredFlag;
		int32 FirstDay = 1;
		int32 RepeatDays = 1;
		int32 StartMinute = 0;
		int32 DurationMinutes = 1;
		int32 MinimumConservation = 0;
		float MinimumRain01 = 0.f;
	};

	struct FEndingDefinition
	{
		FName Id;
		FName TitleId;
		FName EpilogueId;
		FName JournalId;
		int32 MinimumQuests = 0;
		int32 MinimumReputation = -100;
		int32 MinimumConservation = -100;
		int32 MinimumEconomy = -100;
		int32 Priority = 0;
		bool bFallback = false;
	};

	void AddNodeRecords(const FStoryNode& Node);
	bool HasStoryFlag(FName Flag) const;
	FText LocalizeId(FName Id) const;

	TMap<FName, FStoryNode> StoryNodes;
	TMap<FName, FWorldEventDefinition> WorldEventDefinitions;
	TArray<FEndingDefinition> EndingDefinitions;
	FName StartNodeId;
	FName CurrentNodeId;
	TSet<FName> CompletedNodeIds;
	TMap<FName, int32> ChoiceCounts;
	TSet<FName> StoryFlags;
	TSet<FName> JournalEntryIds;
	TSet<FName> MemoryIds;
	TSet<FName> CompletedWorldEventIds;
	FName EndingId;
	int32 ReputationScore = 0;
	int32 ConservationScore = 0;
	int32 EconomyScore = 0;
	int32 CompletedQuestCount = 0;
	int32 NewGamePlusCount = 0;
};
