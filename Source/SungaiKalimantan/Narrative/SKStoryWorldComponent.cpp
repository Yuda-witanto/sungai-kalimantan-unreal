#include "Narrative/SKStoryWorldComponent.h"

#include "Dom/JsonObject.h"
#include "Dom/JsonValue.h"
#include "Engine/GameInstance.h"
#include "SKInventoryComponent.h"
#include "Economy/SKReputationMarketEventComponent.h"
#include "Ecology/SKRiverConservationComponent.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "System/SKLocalizationAccessibilityComponent.h"
#include "System/SKRuntimeDataSubsystem.h"
#include "SungaiKalimantan.h"

namespace
{
bool ReadInteger(const FJsonObject& Object, const TCHAR* Key, int32 Minimum, int32 Maximum, int32& OutValue)
{
	double Value = 0.0;
	if (!Object.TryGetNumberField(Key, Value) || !FMath::IsFinite(Value) ||
		Value < Minimum || Value > Maximum || FMath::FloorToDouble(Value) != Value)
	{
		return false;
	}
	OutValue = static_cast<int32>(Value);
	return true;
}

bool ReadOptionalInteger(const FJsonObject& Object, const TCHAR* Key, int32 DefaultValue,
	int32 Minimum, int32 Maximum, int32& OutValue)
{
	OutValue = DefaultValue;
	return !Object.HasField(Key) || ReadInteger(Object, Key, Minimum, Maximum, OutValue);
}

bool ReadOptionalFloat(const FJsonObject& Object, const TCHAR* Key, float DefaultValue,
	float Minimum, float Maximum, float& OutValue)
{
	double Value = DefaultValue;
	if (Object.HasField(Key) &&
		(!Object.TryGetNumberField(Key, Value) || !FMath::IsFinite(Value) || Value < Minimum || Value > Maximum))
	{
		return false;
	}
	OutValue = static_cast<float>(Value);
	return true;
}

bool ReadRequiredName(const FJsonObject& Object, const TCHAR* Key, FName& OutValue)
{
	FString Value;
	if (!Object.TryGetStringField(Key, Value) || Value.TrimStartAndEnd().IsEmpty())
	{
		return false;
	}
	OutValue = FName(*Value);
	return !OutValue.IsNone();
}

void SortNames(TArray<FName>& Names)
{
	Names.Sort([](const FName& A, const FName& B)
	{
		return A.ToString() < B.ToString();
	});
}
}

USKStoryWorldComponent::USKStoryWorldComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void USKStoryWorldComponent::BeginPlay()
{
	Super::BeginPlay();
	if (UGameInstance* GameInstance = GetWorld() ? GetWorld()->GetGameInstance() : nullptr)
	{
		if (const USKRuntimeDataSubsystem* RuntimeData = GameInstance->GetSubsystem<USKRuntimeDataSubsystem>())
		{
			FString Json;
			if (!RuntimeData->GetDocument(TEXT("story_world"), Json) || !LoadStoryWorldJson(Json))
			{
				UE_LOG(LogSungai, Warning, TEXT("Story/world data unavailable or invalid; narrative remains disabled"));
			}
		}
	}
}

bool USKStoryWorldComponent::LoadStoryWorldJson(const FString& Json)
{
	TSharedPtr<FJsonObject> Root;
	if (!FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Json), Root) || !Root.IsValid())
	{
		return false;
	}

	double SchemaVersion = 0.0;
	FName ParsedStartNode;
	const TArray<TSharedPtr<FJsonValue>>* NodeRecords = nullptr;
	const TArray<TSharedPtr<FJsonValue>>* EventRecords = nullptr;
	const TArray<TSharedPtr<FJsonValue>>* EndingRecords = nullptr;
	if (!Root->TryGetNumberField(TEXT("schema_version"), SchemaVersion) || SchemaVersion != 1.0 ||
		!ReadRequiredName(*Root, TEXT("start_node"), ParsedStartNode) ||
		!Root->TryGetArrayField(TEXT("nodes"), NodeRecords) || !NodeRecords || NodeRecords->Num() == 0 ||
		!Root->TryGetArrayField(TEXT("events"), EventRecords) || !EventRecords ||
		!Root->TryGetArrayField(TEXT("endings"), EndingRecords) || !EndingRecords || EndingRecords->Num() == 0)
	{
		return false;
	}

	TMap<FName, FStoryNode> ParsedNodes;
	TSet<FName> OptionIds;
	for (const TSharedPtr<FJsonValue>& Value : *NodeRecords)
	{
		const TSharedPtr<FJsonObject> Record = Value.IsValid() ? Value->AsObject() : nullptr;
		if (!Record.IsValid())
		{
			return false;
		}
		FStoryNode Node;
		FString NextNode;
		const TArray<TSharedPtr<FJsonValue>>* Choices = nullptr;
		if (!ReadRequiredName(*Record, TEXT("id"), Node.Id) ||
			!ReadRequiredName(*Record, TEXT("text_id"), Node.TextId) ||
			!ReadRequiredName(*Record, TEXT("journal_id"), Node.JournalId) ||
			!ReadRequiredName(*Record, TEXT("memory_id"), Node.MemoryId) ||
			!ReadInteger(*Record, TEXT("chapter"), 1, 3, Node.Chapter) ||
			!Record->TryGetBoolField(TEXT("terminal"), Node.bTerminal) ||
			(Record->HasField(TEXT("reputation_village")) &&
				!ReadRequiredName(*Record, TEXT("reputation_village"), Node.ReputationVillage)) ||
			!Record->TryGetArrayField(TEXT("choices"), Choices) || !Choices ||
			ParsedNodes.Contains(Node.Id))
		{
			return false;
		}
		for (const TSharedPtr<FJsonValue>& ChoiceValue : *Choices)
		{
			const TSharedPtr<FJsonObject> ChoiceRecord = ChoiceValue.IsValid() ? ChoiceValue->AsObject() : nullptr;
			if (!ChoiceRecord.IsValid())
			{
				return false;
			}
			FStoryChoice Choice;
			if (!ReadRequiredName(*ChoiceRecord, TEXT("id"), Choice.Id) ||
				!ReadRequiredName(*ChoiceRecord, TEXT("text_id"), Choice.TextId) ||
				OptionIds.Contains(Choice.Id) ||
				!ReadOptionalInteger(*ChoiceRecord, TEXT("reputation_delta"), 0, -100, 100, Choice.ReputationDelta) ||
				!ReadOptionalInteger(*ChoiceRecord, TEXT("conservation_delta"), 0, -100, 100, Choice.ConservationDelta) ||
				!ReadOptionalInteger(*ChoiceRecord, TEXT("economy_delta"), 0, -100, 100, Choice.EconomyDelta) ||
				!ReadOptionalInteger(*ChoiceRecord, TEXT("money_delta"), 0, -1000000, 1000000, Choice.MoneyDelta))
			{
				return false;
			}
			if (ChoiceRecord->HasField(TEXT("next_node")) &&
				!ReadRequiredName(*ChoiceRecord, TEXT("next_node"), Choice.NextNodeId))
			{
				return false;
			}
			if (ChoiceRecord->HasField(TEXT("flag")) &&
				!ReadRequiredName(*ChoiceRecord, TEXT("flag"), Choice.Flag))
			{
				return false;
			}
			OptionIds.Add(Choice.Id);
			Node.Choices.Add(MoveTemp(Choice));
		}
		if ((Node.bTerminal && !Node.Choices.IsEmpty()) || (!Node.bTerminal && Node.Choices.IsEmpty()))
		{
			return false;
		}
		ParsedNodes.Add(Node.Id, MoveTemp(Node));
	}

	const FStoryNode* StartNode = ParsedNodes.Find(ParsedStartNode);
	if (!StartNode || StartNode->Chapter != 1)
	{
		return false;
	}
	for (const TPair<FName, FStoryNode>& Entry : ParsedNodes)
	{
		for (const FStoryChoice& Choice : Entry.Value.Choices)
		{
			const FStoryNode* Next = ParsedNodes.Find(Choice.NextNodeId);
			if (!Next || Next->Chapter < Entry.Value.Chapter || Next->Chapter > Entry.Value.Chapter + 1)
			{
				return false;
			}
		}
	}

	TSet<FName> Visiting;
	TSet<FName> Resolved;
	TFunction<bool(FName)> VisitNode;
	VisitNode = [&ParsedNodes, &Visiting, &Resolved, &VisitNode](FName NodeId)
	{
		if (Visiting.Contains(NodeId))
		{
			return false;
		}
		if (Resolved.Contains(NodeId))
		{
			return true;
		}
		const FStoryNode* Node = ParsedNodes.Find(NodeId);
		if (!Node)
		{
			return false;
		}
		Visiting.Add(NodeId);
		for (const FStoryChoice& Choice : Node->Choices)
		{
			if (!VisitNode(Choice.NextNodeId))
			{
				return false;
			}
		}
		Visiting.Remove(NodeId);
		Resolved.Add(NodeId);
		return true;
	};
	if (!VisitNode(ParsedStartNode) || Resolved.Num() != ParsedNodes.Num())
	{
		return false;
	}

	TMap<FName, FWorldEventDefinition> ParsedEvents;
	for (const TSharedPtr<FJsonValue>& Value : *EventRecords)
	{
		const TSharedPtr<FJsonObject> Record = Value.IsValid() ? Value->AsObject() : nullptr;
		if (!Record.IsValid())
		{
			return false;
		}
		FWorldEventDefinition Event;
		if (!ReadRequiredName(*Record, TEXT("id"), Event.Id) ||
			!ReadRequiredName(*Record, TEXT("region"), Event.Region) ||
			!ReadRequiredName(*Record, TEXT("title_id"), Event.TitleId) ||
			!ReadRequiredName(*Record, TEXT("description_id"), Event.DescriptionId) ||
			!ReadRequiredName(*Record, TEXT("journal_id"), Event.JournalId) ||
			!ReadRequiredName(*Record, TEXT("memory_id"), Event.MemoryId) ||
			!ReadInteger(*Record, TEXT("first_day"), 1, MAX_int32, Event.FirstDay) ||
			!ReadInteger(*Record, TEXT("repeat_days"), 1, 3650, Event.RepeatDays) ||
			!ReadInteger(*Record, TEXT("start_minute"), 0, 1439, Event.StartMinute) ||
			!ReadInteger(*Record, TEXT("duration_minutes"), 1, 1440, Event.DurationMinutes) ||
			!ReadOptionalInteger(*Record, TEXT("minimum_conservation"), 0, -100, 1000, Event.MinimumConservation) ||
			!ReadOptionalFloat(*Record, TEXT("minimum_rain_01"), 0.f, 0.f, 1.f, Event.MinimumRain01) ||
			ParsedEvents.Contains(Event.Id))
		{
			return false;
		}
		if (Event.StartMinute + Event.DurationMinutes > 1440)
		{
			return false;
		}
		if (Record->HasField(TEXT("required_flag")) &&
			!ReadRequiredName(*Record, TEXT("required_flag"), Event.RequiredFlag))
		{
			return false;
		}
		ParsedEvents.Add(Event.Id, MoveTemp(Event));
	}

	TArray<FEndingDefinition> ParsedEndings;
	TSet<FName> EndingIds;
	int32 FallbackCount = 0;
	for (const TSharedPtr<FJsonValue>& Value : *EndingRecords)
	{
		const TSharedPtr<FJsonObject> Record = Value.IsValid() ? Value->AsObject() : nullptr;
		if (!Record.IsValid())
		{
			return false;
		}
		FEndingDefinition Ending;
		if (!ReadRequiredName(*Record, TEXT("id"), Ending.Id) ||
			!ReadRequiredName(*Record, TEXT("title_id"), Ending.TitleId) ||
			!ReadRequiredName(*Record, TEXT("epilogue_id"), Ending.EpilogueId) ||
			!ReadRequiredName(*Record, TEXT("journal_id"), Ending.JournalId) ||
			!ReadOptionalInteger(*Record, TEXT("minimum_quests"), 0, 0, MAX_int32, Ending.MinimumQuests) ||
			!ReadOptionalInteger(*Record, TEXT("minimum_reputation"), -100, -100, 100, Ending.MinimumReputation) ||
			!ReadOptionalInteger(*Record, TEXT("minimum_conservation"), -100, -100, 1000, Ending.MinimumConservation) ||
			!ReadOptionalInteger(*Record, TEXT("minimum_economy"), -100, -100, 100, Ending.MinimumEconomy) ||
			!ReadInteger(*Record, TEXT("priority"), -100000, 100000, Ending.Priority) ||
			!Record->TryGetBoolField(TEXT("fallback"), Ending.bFallback) ||
			EndingIds.Contains(Ending.Id))
		{
			return false;
		}
		if (Ending.bFallback)
		{
			++FallbackCount;
		}
		EndingIds.Add(Ending.Id);
		ParsedEndings.Add(MoveTemp(Ending));
	}
	if (ParsedEndings.Num() < 2 || FallbackCount != 1)
	{
		return false;
	}
	ParsedEndings.Sort([](const FEndingDefinition& A, const FEndingDefinition& B)
	{
		return A.Priority > B.Priority;
	});

	StoryNodes = MoveTemp(ParsedNodes);
	WorldEventDefinitions = MoveTemp(ParsedEvents);
	EndingDefinitions = MoveTemp(ParsedEndings);
	StartNodeId = ParsedStartNode;
	if (CurrentNodeId.IsNone())
	{
		ResetSaveState();
	}
	else
	{
		FSKStoryWorldSaveState State;
		ExportSaveState(State);
		if (!CanRestoreSaveState(State))
		{
			ResetSaveState();
		}
	}
	return true;
}

bool USKStoryWorldComponent::ChooseStoryOption(FName OptionId)
{
	const FStoryNode* Node = StoryNodes.Find(CurrentNodeId);
	if (!Node || Node->bTerminal || EndingId != NAME_None || OptionId.IsNone())
	{
		return false;
	}
	const FStoryChoice* Choice = Node->Choices.FindByPredicate(
		[OptionId](const FStoryChoice& Candidate) { return Candidate.Id == OptionId; });
	if (!Choice)
	{
		return false;
	}
	USKInventoryComponent* Inventory = GetOwner() ? GetOwner()->FindComponentByClass<USKInventoryComponent>() : nullptr;
	USKReputationMarketEventComponent* Reputation =
		GetOwner() ? GetOwner()->FindComponentByClass<USKReputationMarketEventComponent>() : nullptr;
	if ((Choice->MoneyDelta != 0 && !Inventory) || (Choice->ReputationDelta != 0 && !Reputation))
	{
		return false;
	}
	if (Inventory && (static_cast<int64>(Inventory->MoneyRupiah) + Choice->MoneyDelta < 0 ||
		static_cast<int64>(Inventory->MoneyRupiah) + Choice->MoneyDelta > MAX_int32))
	{
		return false;
	}

	if (Choice->MoneyDelta != 0)
	{
		Inventory->MoneyRupiah += Choice->MoneyDelta;
	}
	if (Choice->ReputationDelta != 0)
	{
		Reputation->AddReputation(Node->ReputationVillage, Choice->ReputationDelta);
	}
	ReputationScore = FMath::Clamp(ReputationScore + Choice->ReputationDelta, -100, 100);
	ConservationScore = FMath::Clamp(ConservationScore + Choice->ConservationDelta, -100, 1000);
	EconomyScore = FMath::Clamp(EconomyScore + Choice->EconomyDelta, -100, 100);
	ChoiceCounts.FindOrAdd(Choice->Id) = static_cast<int32>(
		FMath::Min<int64>(static_cast<int64>(ChoiceCounts.FindRef(Choice->Id)) + 1, MAX_int32));
	if (!Choice->Flag.IsNone())
	{
		StoryFlags.Add(Choice->Flag);
	}
	CompletedNodeIds.Add(Node->Id);
	CurrentNodeId = Choice->NextNodeId;
	if (const FStoryNode* NextNode = StoryNodes.Find(CurrentNodeId))
	{
		AddNodeRecords(*NextNode);
	}
	return true;
}

FText USKStoryWorldComponent::GetCurrentStoryText() const
{
	const FStoryNode* Node = StoryNodes.Find(CurrentNodeId);
	return Node ? LocalizeId(Node->TextId) : FText::GetEmpty();
}

TArray<FName> USKStoryWorldComponent::GetCurrentStoryOptions() const
{
	TArray<FName> Options;
	if (const FStoryNode* Node = StoryNodes.Find(CurrentNodeId))
	{
		for (const FStoryChoice& Choice : Node->Choices)
		{
			Options.Add(Choice.Id);
		}
	}
	return Options;
}

FText USKStoryWorldComponent::GetStoryOptionText(FName OptionId) const
{
	if (const FStoryNode* Node = StoryNodes.Find(CurrentNodeId))
	{
		if (const FStoryChoice* Choice = Node->Choices.FindByPredicate(
			[OptionId](const FStoryChoice& Candidate) { return Candidate.Id == OptionId; }))
		{
			return LocalizeId(Choice->TextId);
		}
	}
	return FText::GetEmpty();
}

TArray<FName> USKStoryWorldComponent::GetJournalEntries() const
{
	TArray<FName> Entries = JournalEntryIds.Array();
	SortNames(Entries);
	return Entries;
}

TArray<FName> USKStoryWorldComponent::GetMemoryGallery() const
{
	TArray<FName> Memories = MemoryIds.Array();
	SortNames(Memories);
	return Memories;
}

TArray<FName> USKStoryWorldComponent::GetActiveWorldEvents(int32 WorldDay, int32 MinuteOfDay, FName Region,
	float Rain01, int32 InConservationScore) const
{
	TArray<FName> ActiveEvents;
	if (WorldDay < 1 || MinuteOfDay < 0 || MinuteOfDay >= 1440 || Region.IsNone() ||
		!FMath::IsFinite(Rain01) || Rain01 < 0.f || Rain01 > 1.f)
	{
		return ActiveEvents;
	}
	for (const TPair<FName, FWorldEventDefinition>& Entry : WorldEventDefinitions)
	{
		const FWorldEventDefinition& Event = Entry.Value;
		if (CompletedWorldEventIds.Contains(Event.Id) || Event.Region != Region ||
			WorldDay < Event.FirstDay || (WorldDay - Event.FirstDay) % Event.RepeatDays != 0 ||
			MinuteOfDay < Event.StartMinute || MinuteOfDay >= Event.StartMinute + Event.DurationMinutes ||
			Rain01 < Event.MinimumRain01 || InConservationScore < Event.MinimumConservation ||
			(!Event.RequiredFlag.IsNone() && !HasStoryFlag(Event.RequiredFlag)))
		{
			continue;
		}
		ActiveEvents.Add(Event.Id);
	}
	SortNames(ActiveEvents);
	return ActiveEvents;
}

bool USKStoryWorldComponent::RecordWorldEvent(FName EventId)
{
	const FWorldEventDefinition* Event = WorldEventDefinitions.Find(EventId);
	if (!Event || CompletedWorldEventIds.Contains(EventId))
	{
		return false;
	}
	CompletedWorldEventIds.Add(EventId);
	JournalEntryIds.Add(Event->JournalId);
	MemoryIds.Add(Event->MemoryId);
	return true;
}

FText USKStoryWorldComponent::GetWorldEventTitle(FName EventId) const
{
	const FWorldEventDefinition* Event = WorldEventDefinitions.Find(EventId);
	return Event ? LocalizeId(Event->TitleId) : FText::GetEmpty();
}

FText USKStoryWorldComponent::GetWorldEventDescription(FName EventId) const
{
	const FWorldEventDefinition* Event = WorldEventDefinitions.Find(EventId);
	return Event ? LocalizeId(Event->DescriptionId) : FText::GetEmpty();
}

FName USKStoryWorldComponent::ResolveEnding()
{
	const FStoryNode* Node = StoryNodes.Find(CurrentNodeId);
	if (!Node || !Node->bTerminal || !EndingId.IsNone())
	{
		return EndingId;
	}
	if (const USKReputationMarketEventComponent* Reputation =
		GetOwner() ? GetOwner()->FindComponentByClass<USKReputationMarketEventComponent>() : nullptr)
	{
		if (const int32* VillageReputation = Reputation->Reputation.Find(TEXT("KampungLanting")))
		{
			ReputationScore = FMath::Clamp(*VillageReputation, -100, 100);
		}
	}
	if (const USKRiverConservationComponent* Conservation =
		GetOwner() ? GetOwner()->FindComponentByClass<USKRiverConservationComponent>() : nullptr)
	{
		ConservationScore = FMath::Clamp(ConservationScore + Conservation->TrashCollected +
			Conservation->TreesPlanted, -100, 1000);
	}
	const FEndingDefinition* Fallback = nullptr;
	for (const FEndingDefinition& Ending : EndingDefinitions)
	{
		if (Ending.bFallback)
		{
			Fallback = &Ending;
			continue;
		}
		if (CompletedQuestCount >= Ending.MinimumQuests &&
			ReputationScore >= Ending.MinimumReputation &&
			ConservationScore >= Ending.MinimumConservation &&
			EconomyScore >= Ending.MinimumEconomy)
		{
			EndingId = Ending.Id;
			JournalEntryIds.Add(Ending.JournalId);
			return EndingId;
		}
	}
	if (Fallback)
	{
		EndingId = Fallback->Id;
		JournalEntryIds.Add(Fallback->JournalId);
	}
	return EndingId;
}

FText USKStoryWorldComponent::GetEndingTitle() const
{
	const FEndingDefinition* Ending = EndingDefinitions.FindByPredicate(
		[this](const FEndingDefinition& Candidate) { return Candidate.Id == EndingId; });
	return Ending ? LocalizeId(Ending->TitleId) : FText::GetEmpty();
}

FText USKStoryWorldComponent::GetEndingEpilogue() const
{
	const FEndingDefinition* Ending = EndingDefinitions.FindByPredicate(
		[this](const FEndingDefinition& Candidate) { return Candidate.Id == EndingId; });
	return Ending ? LocalizeId(Ending->EpilogueId) : FText::GetEmpty();
}

void USKStoryWorldComponent::RecordQuestCompleted()
{
	CompletedQuestCount = FMath::Min(CompletedQuestCount + 1, MAX_int32);
}

void USKStoryWorldComponent::StartNewGamePlus()
{
	if (NewGamePlusCount < MAX_int32)
	{
		++NewGamePlusCount;
	}
	CurrentNodeId = StartNodeId;
	CompletedNodeIds.Reset();
	StoryFlags.Reset();
	CompletedWorldEventIds.Reset();
	ReputationScore = 0;
	ConservationScore = 0;
	EconomyScore = 0;
	CompletedQuestCount = 0;
	EndingId = NAME_None;
	if (const FStoryNode* Node = StoryNodes.Find(CurrentNodeId))
	{
		AddNodeRecords(*Node);
	}
}

void USKStoryWorldComponent::ExportSaveState(FSKStoryWorldSaveState& OutState) const
{
	OutState.CurrentNodeId = CurrentNodeId;
	OutState.CompletedNodeIds = CompletedNodeIds;
	OutState.ChoiceCounts = ChoiceCounts;
	OutState.StoryFlags = StoryFlags;
	OutState.JournalEntryIds = JournalEntryIds;
	OutState.MemoryIds = MemoryIds;
	OutState.CompletedWorldEventIds = CompletedWorldEventIds;
	OutState.EndingId = EndingId;
	OutState.ReputationScore = ReputationScore;
	OutState.ConservationScore = ConservationScore;
	OutState.EconomyScore = EconomyScore;
	OutState.CompletedQuestCount = CompletedQuestCount;
	OutState.NewGamePlusCount = NewGamePlusCount;
}

bool USKStoryWorldComponent::CanRestoreSaveState(const FSKStoryWorldSaveState& State) const
{
	if (StoryNodes.IsEmpty() || !StoryNodes.Contains(State.CurrentNodeId) ||
		State.ReputationScore < -100 || State.ReputationScore > 100 ||
		State.ConservationScore < -100 || State.ConservationScore > 1000 ||
		State.EconomyScore < -100 || State.EconomyScore > 100 ||
		State.CompletedQuestCount < 0 || State.NewGamePlusCount < 0)
	{
		return false;
	}
	for (FName Id : State.CompletedNodeIds)
	{
		if (!StoryNodes.Contains(Id))
		{
			return false;
		}
	}
	for (const TPair<FName, int32>& Choice : State.ChoiceCounts)
	{
		bool bKnownChoice = false;
		for (const TPair<FName, FStoryNode>& Node : StoryNodes)
		{
			bKnownChoice |= Node.Value.Choices.ContainsByPredicate([&Choice](const FStoryChoice& Option)
			{
				return Option.Id == Choice.Key;
			});
		}
		if (Choice.Key.IsNone() || Choice.Value < 0 || !bKnownChoice)
		{
			return false;
		}
	}
	for (FName Flag : State.StoryFlags)
	{
		bool bKnownFlag = false;
		for (const TPair<FName, FStoryNode>& Node : StoryNodes)
		{
			bKnownFlag |= Node.Value.Choices.ContainsByPredicate([Flag](const FStoryChoice& Option)
			{
				return Option.Flag == Flag;
			});
		}
		if (!bKnownFlag)
		{
			return false;
		}
	}
	for (FName EventId : State.CompletedWorldEventIds)
	{
		if (!WorldEventDefinitions.Contains(EventId))
		{
			return false;
		}
	}
	for (FName EntryId : State.JournalEntryIds)
	{
		bool bStoryEntry = false;
		for (const TPair<FName, FStoryNode>& Node : StoryNodes)
		{
			bStoryEntry |= Node.Value.JournalId == EntryId;
		}
		bool bEventEntry = false;
		for (const TPair<FName, FWorldEventDefinition>& Event : WorldEventDefinitions)
		{
			bEventEntry |= Event.Value.JournalId == EntryId;
		}
		const bool bEndingEntry = EndingDefinitions.ContainsByPredicate([EntryId](const FEndingDefinition& Ending)
		{
			return Ending.JournalId == EntryId;
		});
		if (!bStoryEntry && !bEventEntry && !bEndingEntry)
		{
			return false;
		}
	}
	for (FName MemoryId : State.MemoryIds)
	{
		bool bStoryMemory = false;
		for (const TPair<FName, FStoryNode>& Node : StoryNodes)
		{
			bStoryMemory |= Node.Value.MemoryId == MemoryId;
		}
		bool bEventMemory = false;
		for (const TPair<FName, FWorldEventDefinition>& Event : WorldEventDefinitions)
		{
			bEventMemory |= Event.Value.MemoryId == MemoryId;
		}
		if (!bStoryMemory && !bEventMemory)
		{
			return false;
		}
	}
	if (!State.EndingId.IsNone() &&
		(!StoryNodes.FindRef(State.CurrentNodeId).bTerminal ||
			!EndingDefinitions.ContainsByPredicate([&State](const FEndingDefinition& Ending) { return Ending.Id == State.EndingId; })))
	{
		return false;
	}
	return true;
}

bool USKStoryWorldComponent::RestoreSaveState(const FSKStoryWorldSaveState& State)
{
	if (!CanRestoreSaveState(State))
	{
		return false;
	}
	CurrentNodeId = State.CurrentNodeId;
	CompletedNodeIds = State.CompletedNodeIds;
	ChoiceCounts = State.ChoiceCounts;
	StoryFlags = State.StoryFlags;
	JournalEntryIds = State.JournalEntryIds;
	MemoryIds = State.MemoryIds;
	CompletedWorldEventIds = State.CompletedWorldEventIds;
	EndingId = State.EndingId;
	ReputationScore = State.ReputationScore;
	ConservationScore = State.ConservationScore;
	EconomyScore = State.EconomyScore;
	CompletedQuestCount = State.CompletedQuestCount;
	NewGamePlusCount = State.NewGamePlusCount;
	return true;
}

void USKStoryWorldComponent::ResetSaveState()
{
	CurrentNodeId = StartNodeId;
	CompletedNodeIds.Reset();
	ChoiceCounts.Reset();
	StoryFlags.Reset();
	JournalEntryIds.Reset();
	MemoryIds.Reset();
	CompletedWorldEventIds.Reset();
	EndingId = NAME_None;
	ReputationScore = 0;
	ConservationScore = 0;
	EconomyScore = 0;
	CompletedQuestCount = 0;
	NewGamePlusCount = 0;
	if (const FStoryNode* Node = StoryNodes.Find(CurrentNodeId))
	{
		AddNodeRecords(*Node);
	}
}

void USKStoryWorldComponent::AddNodeRecords(const FStoryNode& Node)
{
	JournalEntryIds.Add(Node.JournalId);
	MemoryIds.Add(Node.MemoryId);
}

bool USKStoryWorldComponent::HasStoryFlag(FName Flag) const
{
	return StoryFlags.Contains(Flag);
}

FText USKStoryWorldComponent::LocalizeId(FName Id) const
{
	if (const USKLocalizationAccessibilityComponent* Localization =
		GetOwner() ? GetOwner()->FindComponentByClass<USKLocalizationAccessibilityComponent>() : nullptr)
	{
		return Localization->Localize(Id);
	}
	return FText::FromName(Id);
}
