#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "Narrative/SKStoryWorldComponent.h"
#include "SKInventoryComponent.h"
#include "SKSaveManagerComponent.h"
#include "Economy/SKReputationMarketEventComponent.h"
#include "GameFramework/Actor.h"

namespace
{
FString Stage18StoryJson()
{
	return TEXT("{\"schema_version\":1,\"start_node\":\"start\",\"nodes\":[")
		TEXT("{\"id\":\"start\",\"chapter\":1,\"text_id\":\"story_start\",\"journal_id\":\"journal_start\",\"memory_id\":\"memory_start\",\"terminal\":false,\"choices\":[")
		TEXT("{\"id\":\"protect\",\"text_id\":\"choice_protect\",\"next_node\":\"middle\",\"reputation_delta\":5,\"conservation_delta\":8,\"economy_delta\":5,\"money_delta\":100,\"flag\":\"river_protected\"},")
		TEXT("{\"id\":\"leave\",\"text_id\":\"choice_leave\",\"next_node\":\"middle\"}]},")
		TEXT("{\"id\":\"middle\",\"chapter\":2,\"text_id\":\"story_middle\",\"journal_id\":\"journal_middle\",\"memory_id\":\"memory_middle\",\"terminal\":false,\"choices\":[")
		TEXT("{\"id\":\"finish\",\"text_id\":\"choice_finish\",\"next_node\":\"end\"}]},")
		TEXT("{\"id\":\"end\",\"chapter\":3,\"text_id\":\"story_end\",\"journal_id\":\"journal_end\",\"memory_id\":\"memory_end\",\"terminal\":true,\"choices\":[]}],")
		TEXT("\"events\":[{\"id\":\"market\",\"region\":\"SungaiUtama\",\"title_id\":\"market_title\",\"description_id\":\"market_description\",\"journal_id\":\"journal_market\",\"memory_id\":\"memory_market\",")
		TEXT("\"first_day\":1,\"repeat_days\":2,\"start_minute\":300,\"duration_minutes\":60,\"minimum_conservation\":4,\"required_flag\":\"river_protected\"}],")
		TEXT("\"endings\":[")
		TEXT("{\"id\":\"guardian\",\"title_id\":\"guardian_title\",\"epilogue_id\":\"guardian_epilogue\",\"journal_id\":\"journal_guardian\",\"minimum_quests\":1,\"minimum_reputation\":5,\"minimum_conservation\":8,\"minimum_economy\":0,\"priority\":10,\"fallback\":false},")
		TEXT("{\"id\":\"community\",\"title_id\":\"community_title\",\"epilogue_id\":\"community_epilogue\",\"journal_id\":\"journal_community\",\"minimum_quests\":0,\"minimum_reputation\":0,\"minimum_conservation\":0,\"minimum_economy\":5,\"priority\":1,\"fallback\":false},")
		TEXT("{\"id\":\"memory\",\"title_id\":\"memory_title\",\"epilogue_id\":\"memory_epilogue\",\"journal_id\":\"journal_memory\",\"minimum_quests\":0,\"minimum_reputation\":-100,\"minimum_conservation\":-100,\"minimum_economy\":-100,\"priority\":-100,\"fallback\":true}]}");
}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSKStage18StoryWorldTest,
	"SungaiKalimantan.Stage18.StoryEventsEndingsAndNewGamePlus",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FSKStage18StoryWorldTest::RunTest(const FString&)
{
	AActor* Owner = NewObject<AActor>();
	USKStoryWorldComponent* Story = NewObject<USKStoryWorldComponent>(Owner);
	Owner->AddInstanceComponent(Story);
	USKInventoryComponent* Inventory = NewObject<USKInventoryComponent>(Owner);
	Owner->AddInstanceComponent(Inventory);
	USKReputationMarketEventComponent* Reputation = NewObject<USKReputationMarketEventComponent>(Owner);
	Owner->AddInstanceComponent(Reputation);

	const FString Json = Stage18StoryJson();
	TestTrue(TEXT("three-act story and event definitions load"), Story->LoadStoryWorldJson(Json));
	TestEqual(TEXT("story begins at its stable entry node"), Story->GetCurrentStoryNode(), FName(TEXT("start")));
	TestFalse(TEXT("unknown choice cannot advance the story"), Story->ChooseStoryOption(TEXT("unknown")));
	TestTrue(TEXT("valid choice applies its money and reputation effects"), Story->ChooseStoryOption(TEXT("protect")));
	TestEqual(TEXT("choice credits wallet"), Inventory->MoneyRupiah, 100);
	TestEqual(TEXT("choice changes village reputation"), Reputation->Reputation.FindRef(TEXT("KampungLanting")), 5);
	TestTrue(TEXT("choice activates a deterministic scheduled event"),
		Story->GetActiveWorldEvents(1, 300, TEXT("SungaiUtama"), 0.f, 8).Contains(TEXT("market")));
	TestFalse(TEXT("event is absent on a non-scheduled day"),
		Story->GetActiveWorldEvents(2, 300, TEXT("SungaiUtama"), 0.f, 8).Contains(TEXT("market")));
	TestFalse(TEXT("event trigger rejects insufficient conservation"),
		Story->GetActiveWorldEvents(3, 300, TEXT("SungaiUtama"), 0.f, 3).Contains(TEXT("market")));
	TestTrue(TEXT("completed event is journaled once"), Story->RecordWorldEvent(TEXT("market")));
	TestFalse(TEXT("completed event cannot be recorded twice"), Story->RecordWorldEvent(TEXT("market")));
	TestTrue(TEXT("story reaches its terminal node"), Story->ChooseStoryOption(TEXT("finish")));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSKStage18SaveEndingTest,
	"SungaiKalimantan.Stage18.BranchingEndingSaveAndNewGamePlus",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FSKStage18SaveEndingTest::RunTest(const FString&)
{
	const FString Json = Stage18StoryJson();
	AActor* Owner = NewObject<AActor>();
	USKStoryWorldComponent* Story = NewObject<USKStoryWorldComponent>(Owner);
	Owner->AddInstanceComponent(Story);
	USKInventoryComponent* Inventory = NewObject<USKInventoryComponent>(Owner);
	Owner->AddInstanceComponent(Inventory);
	USKReputationMarketEventComponent* Reputation = NewObject<USKReputationMarketEventComponent>(Owner);
	Owner->AddInstanceComponent(Reputation);
	TestTrue(TEXT("story definition loads"), Story->LoadStoryWorldJson(Json));
	TestTrue(TEXT("conservation choice is accepted"), Story->ChooseStoryOption(TEXT("protect")));
	TestTrue(TEXT("second act transition is accepted"), Story->ChooseStoryOption(TEXT("finish")));
	TestTrue(TEXT("terminal story transition is accepted"), Story->ChooseStoryOption(TEXT("finish")));
	Story->RecordQuestCompleted();
	TestEqual(TEXT("ending follows quest, reputation and conservation outcomes"),
		Story->ResolveEnding(), FName(TEXT("guardian")));

	FSKStoryWorldSaveState SavedState;
	Story->ExportSaveState(SavedState);
	TestTrue(TEXT("valid narrative state passes save validation"), Story->CanRestoreSaveState(SavedState));
	TestTrue(TEXT("journal and memory gallery retain story records"),
		SavedState.JournalEntryIds.Contains(TEXT("journal_start")) &&
		SavedState.MemoryIds.Contains(TEXT("memory_end")));
	USKStoryWorldComponent* Restored = NewObject<USKStoryWorldComponent>();
	Restored->LoadStoryWorldJson(Json);
	TestTrue(TEXT("narrative save state restores"), Restored->RestoreSaveState(SavedState));
	TestEqual(TEXT("ending persists through save restore"), Restored->ResolveEnding(), FName(TEXT("guardian")));
	Restored->StartNewGamePlus();
	FSKStoryWorldSaveState NewGameState;
	Restored->ExportSaveState(NewGameState);
	TestEqual(TEXT("New Game+ returns to the beginning"), NewGameState.CurrentNodeId, FName(TEXT("start")));
	TestEqual(TEXT("New Game+ increments its cycle counter"), NewGameState.NewGamePlusCount, 1);
	TestTrue(TEXT("New Game+ preserves the choice-history gallery"), NewGameState.ChoiceCounts.Contains(TEXT("protect")));
	TestTrue(TEXT("save schema accepts versions 11 and 12"), USKSaveManagerComponent::IsValidSaveVersion(11) &&
		USKSaveManagerComponent::IsValidSaveVersion(12));
	TestFalse(TEXT("save schema rejects an unsupported future version"), USKSaveManagerComponent::IsValidSaveVersion(13));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSKStage18FallbackAndGraphValidationTest,
	"SungaiKalimantan.Stage18.FallbackAndAtomicDataValidation",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FSKStage18FallbackAndGraphValidationTest::RunTest(const FString&)
{
	USKStoryWorldComponent* Story = NewObject<USKStoryWorldComponent>();
	const FString Json = Stage18StoryJson();
	TestTrue(TEXT("valid graph loads"), Story->LoadStoryWorldJson(Json));
	TestTrue(TEXT("low-impact choice advances"), Story->ChooseStoryOption(TEXT("leave")));
	TestTrue(TEXT("middle node can be completed"), Story->ChooseStoryOption(TEXT("finish")));
	TestTrue(TEXT("terminal node can be reached"), Story->ChooseStoryOption(TEXT("finish")));
	TestEqual(TEXT("fallback ending prevents an ending softlock"), Story->ResolveEnding(), FName(TEXT("memory")));
	const FName NodeBeforeInvalidUpdate = Story->GetCurrentStoryNode();
	FString CyclicJson = Json;
	CyclicJson.ReplaceInline(TEXT("\"next_node\":\"end\""), TEXT("\"next_node\":\"start\""));
	TestFalse(TEXT("cyclic story graph is rejected"), Story->LoadStoryWorldJson(CyclicJson));
	TestEqual(TEXT("invalid graph update preserves current state"), Story->GetCurrentStoryNode(), NodeBeforeInvalidUpdate);
	FSKStoryWorldSaveState InvalidState;
	Story->ExportSaveState(InvalidState);
	InvalidState.CurrentNodeId = TEXT("missing_node");
	TestFalse(TEXT("unknown saved node is rejected atomically"), Story->RestoreSaveState(InvalidState));
	return true;
}
#endif
