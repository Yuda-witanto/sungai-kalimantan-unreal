#include "Misc/AutomationTest.h"
#include "SKAudioManager.h"
#include "SKMinimapComponent.h"
#include "SKSaveManagerComponent.h"
#include "Narrative/SKDialogueQuestComponent.h"
#include "GameFramework/Actor.h"
#include "System/SKLocalizationAccessibilityComponent.h"
#include "System/SKPhotoEncyclopediaAchievementComponent.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSKStage13LocalizationAccessibilityTest,
	"SungaiKalimantan.Stage13.LocalizationAccessibility",
	EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)

bool FSKStage13LocalizationAccessibilityTest::RunTest(const FString&)
{
	AActor* Owner=NewObject<AActor>();
	USKLocalizationAccessibilityComponent* Localization=NewObject<USKLocalizationAccessibilityComponent>(Owner);
	Owner->AddInstanceComponent(Localization);
	const FString Json=TEXT("{\"id\":{\"market\":\"Pasar\",\"hello\":\"Halo\"},\"en\":{\"market\":\"Market\",\"hello\":\"Hello\"}}");
	TestTrue(TEXT("valid bilingual table loads"),Localization->LoadLocalizationJson(Json));
	TestEqual(TEXT("default language is Indonesian"),Localization->Localize(TEXT("market")).ToString(),FString(TEXT("Pasar")));
	Localization->SetLanguage(TEXT("en"));
	TestEqual(TEXT("English table resolves"),Localization->Localize(TEXT("hello")).ToString(),FString(TEXT("Hello")));
	TestEqual(TEXT("unknown key falls back to key"),Localization->Localize(TEXT("missing_key")).ToString(),FString(TEXT("missing_key")));
	TestFalse(TEXT("incomplete table is rejected"),Localization->LoadLocalizationJson(TEXT("{\"id\":{\"only_id\":\"Ada\"},\"en\":{\"other\":\"Missing\"}}")));
	TestEqual(TEXT("rejected table preserves previous values"),Localization->Localize(TEXT("hello")).ToString(),FString(TEXT("Hello")));
	Localization->SetLanguage(TEXT("unsupported"));
	TestEqual(TEXT("unsupported language falls back to Indonesian"),Localization->Language,FName(TEXT("id")));
	Localization->SetAccessibility(2.f,true,true,false,false,true,true);
	TestEqual(TEXT("text scaling is clamped"),Localization->TextScale,1.5f);
	TestTrue(TEXT("contrast/reduce motion preferences apply"),Localization->bHighContrast&&Localization->bReduceMotion);
	TestFalse(TEXT("subtitle preference applies"),Localization->bSubtitles);
	USKDialogueQuestComponent* Quest=NewObject<USKDialogueQuestComponent>(Owner);
	Owner->AddInstanceComponent(Quest);
	const FString QuestJson=TEXT("{\"quests\":[{\"id\":\"q\",\"title\":\"Judul ID\",\"title_en\":\"English title\",\"giver\":\"npc\",\"species\":\"baung\",\"count\":1,\"reward_rupiah\":0,\"reward_xp\":0,\"dialogue\":{\"offer\":\"Dialog ID\",\"progress\":\"Progres ID\",\"complete\":\"Selesai ID\"},\"dialogue_en\":{\"offer\":\"English dialogue\",\"progress\":\"English progress\",\"complete\":\"English complete\"}}]}");
	TestTrue(TEXT("bilingual quest data parses"),Quest->LoadQuestsJson(QuestJson));
	Localization->SetLanguage(TEXT("id"));
	TestEqual(TEXT("Indonesian dialogue is the default"),Quest->NextLine(TEXT("q")).ToString(),FString(TEXT("Dialog ID")));
	Localization->SetLanguage(TEXT("en"));
	TestEqual(TEXT("English dialogue resolves"),Quest->NextLine(TEXT("q")).ToString(),FString(TEXT("English dialogue")));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSKStage13AchievementAudioMinimapTest,
	"SungaiKalimantan.Stage13.AchievementAudioMinimap",
	EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)

bool FSKStage13AchievementAudioMinimapTest::RunTest(const FString&)
{
	USKPhotoEncyclopediaAchievementComponent* Achievements=NewObject<USKPhotoEncyclopediaAchievementComponent>();
	const FString Json=TEXT("{\"achievements\":[{\"id\":\"Explorer\",\"category\":\"exploration\",\"threshold\":2,\"reward_rupiah\":100},{\"id\":\"PawangBaung\",\"category\":\"fishing\",\"threshold\":2,\"reward_rupiah\":10},{\"id\":\"RajaBubu\",\"category\":\"fishing\",\"threshold\":2,\"reward_rupiah\":10}]}");
	TestTrue(TEXT("achievement definitions load"),Achievements->LoadAchievementsJson(Json));
	TestTrue(TEXT("new region is recorded"),Achievements->RecordExploration(TEXT("UpperRiver")));
	TestFalse(TEXT("same region cannot inflate progress"),Achievements->RecordExploration(TEXT("UpperRiver")));
	TestFalse(TEXT("threshold not reached early"),Achievements->Achievements.Contains(TEXT("Explorer")));
	Achievements->RecordExploration(TEXT("Mangrove"));
	TestTrue(TEXT("exploration achievement unlocks at threshold"),Achievements->Achievements.Contains(TEXT("Explorer")));
	int32 FullWallet=MAX_int32;
	TestFalse(TEXT("overflowing reward is rejected"),Achievements->ClaimReward(TEXT("Explorer"),FullWallet));
	TestEqual(TEXT("overflow rejection preserves wallet"),FullWallet,MAX_int32);
	int32 Money=500;
	TestTrue(TEXT("reward can be claimed once"),Achievements->ClaimReward(TEXT("Explorer"),Money));
	TestEqual(TEXT("reward credits money"),Money,600);
	TestFalse(TEXT("claimed achievement reward cannot duplicate"),Achievements->ClaimReward(TEXT("Explorer"),Money));
	TestEqual(TEXT("duplicate claim does not change wallet"),Money,600);
	TestTrue(TEXT("conservation action is counted once"),Achievements->RecordConservationAction(TEXT("replant-01")));
	TestFalse(TEXT("duplicate conservation event is rejected"),Achievements->RecordConservationAction(TEXT("replant-01")));
	TestEqual(TEXT("conservation counter stays unique"),Achievements->ConservationActions,1);
	Achievements->RecordSpeciesCatch(TEXT("baung"));
	Achievements->RecordSpeciesCatch(TEXT("baung"));
	TestTrue(TEXT("baung achievement unlocks from catches"),Achievements->Achievements.Contains(TEXT("PawangBaung")));
	Achievements->RecordBubuCatch(1);Achievements->RecordBubuCatch(1);
	TestTrue(TEXT("bubu achievement unlocks from collected traps"),Achievements->Achievements.Contains(TEXT("RajaBubu")));

	USKMinimapComponent* Minimap=NewObject<USKMinimapComponent>();
	TestEqual(TEXT("nearest known landmark resolves"),Minimap->NearestMarker(FVector(100,50,0)).Id,FName(TEXT("dermaga")));
	TestTrue(TEXT("world coordinates map into bounded UV"),Minimap->WorldToMinimapUV(FVector(10000000,-10000000,0)).Equals(FVector2D(1.f,1.f)));
	TestTrue(TEXT("minimap data replaces fallback markers"),Minimap->LoadMarkersJson(TEXT("[{\"id\":\"test\",\"label\":\"Test marker\",\"x\":0,\"y\":0}]")));
	TestEqual(TEXT("loaded minimap marker is queryable"),Minimap->NearestMarker(FVector::ZeroVector).Id,FName(TEXT("test")));
	TestFalse(TEXT("invalid minimap data is rejected"),Minimap->LoadMarkersJson(TEXT("[{\"id\":\"bad\",\"x\":\"not-a-number\"}]")));
	TestEqual(TEXT("invalid minimap data preserves fallback"),Minimap->Markers.Num(),1);
	Minimap->WorldExtentCm=0.f;
	TestTrue(TEXT("invalid minimap extent remains finite"),Minimap->WorldToMinimapUV(FVector::ZeroVector).ContainsNaN()==false);

	ASKAudioManager* Audio=NewObject<ASKAudioManager>();
	Audio->MasterVolume=0.8f;Audio->AmbienceVolume=0.5f;Audio->DialogueDuckDepth=0.5f;
	TestTrue(TEXT("ambience level is safe before dialogue"),FMath::IsNearlyEqual(Audio->GetBusVolume(TEXT("Ambience")),0.4f));
	Audio->SetDialogActive(true);
	TestTrue(TEXT("dialogue ducks ambience"),FMath::IsNearlyEqual(Audio->GetBusVolume(TEXT("Ambience")),0.2f));
	TestEqual(TEXT("dialogue itself remains unducked"),Audio->GetBusVolume(TEXT("Dialogue")),0.8f);
	TestTrue(TEXT("save schema accepts v10"),USKSaveManagerComponent::IsValidSaveVersion(10));
	TestTrue(TEXT("save schema accepts v11"),USKSaveManagerComponent::IsValidSaveVersion(11));
	TestTrue(TEXT("save schema accepts v12"),USKSaveManagerComponent::IsValidSaveVersion(12));
	TestFalse(TEXT("save schema rejects future unsupported version"),USKSaveManagerComponent::IsValidSaveVersion(13));
	return true;
}
