#include "Misc/AutomationTest.h"
#include "Assets/SKProceduralMeshFactory.h"
#include "Animation/SKAnimStateComponent.h"
#include "Narrative/SKDialogueQuestComponent.h"
#include "SKInventoryComponent.h"
#include "System/SKTutorialComponent.h"
#include "System/SKAndroidGraphicsSettings.h"
#include "System/SKProfilingBudgetComponent.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSKStage8QuestTutorialTest,"SungaiKalimantan.Stage8.QuestTutorial",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FSKStage8QuestTutorialTest::RunTest(const FString&){
 auto* Q=NewObject<USKDialogueQuestComponent>();
 TestTrue(TEXT("accept"),Q->AcceptQuest("quest_baung_malam"));
 TestEqual(TEXT("negative catch ignored"),Q->RecordCatch("baung",-1),0);
 TestEqual(TEXT("single catch progresses quest"),Q->RecordCatch("baung",1),1);
 const TArray<FSKDialogueQuestSaveState> InProgress=Q->GetSaveState();
 auto* Restored=NewObject<USKDialogueQuestComponent>();
 TestTrue(TEXT("quest state restores"),Restored->RestoreSaveState(InProgress));
 TestEqual(TEXT("progress restored"),Restored->GetSaveState()[0].Progress,1);
 TArray<FSKDialogueQuestSaveState> InvalidState=InProgress;
 InvalidState[0].Progress=-1;
 TestFalse(TEXT("invalid quest state rejected"),Restored->RestoreSaveState(InvalidState));
 TestFalse(TEXT("locked quest rejects early acceptance"),Q->AcceptQuest("quest_kepiting_bakau"));
 TestEqual(TEXT("catch"),Q->RecordCatch("baung",2),1);
 int32 Rp=0,XP=0;TestTrue(TEXT("claim"),Q->ClaimQuest("quest_baung_malam",Rp,XP));
 TestTrue(TEXT("reward"),Rp>0&&XP>0);
 TestTrue(TEXT("completed prerequisite unlocks next quest"),Q->AcceptQuest("quest_kepiting_bakau"));
 TestEqual(TEXT("crab catch maps to quest"),Q->RecordCatch("KepitingBakau",3),1);
 TestFalse(TEXT("no double claim"),Q->ClaimQuest("quest_baung_malam",Rp,XP));
 TestTrue(TEXT("negative reputation dialogue"),Q->NextLineForReputation("quest_baung_malam",-10).ToString().StartsWith(TEXT("Sungai perlu")));
 TestTrue(TEXT("missing branch falls back"),Q->NextLineForReputation("quest_udang_galah",0).ToString().StartsWith(TEXT("Pengepul")));
 TestTrue(TEXT("positive reputation dialogue"),Q->NextLineForReputation("quest_udang_galah",10).ToString().StartsWith(TEXT("Kualitas")));
 TestTrue(TEXT("unknown quest has no dialogue"),Q->NextLine("missing_quest").IsEmpty());
 Q->Quests[0].CompleteLines.Empty();
 TestTrue(TEXT("missing completion line falls back"),Q->NextLine("quest_baung_malam").ToString().StartsWith(TEXT("Lubuknya")));
 auto* RewardQ=NewObject<USKDialogueQuestComponent>();auto* Inventory=NewObject<USKInventoryComponent>();
 Inventory->MoneyRupiah=1000;
 RewardQ->AcceptQuest("quest_baung_malam");RewardQ->RecordCatch("baung",2);
 int32 PriorXP=0;TestTrue(TEXT("first quest reward claimed"),RewardQ->ClaimQuestReward("quest_baung_malam",Inventory,PriorXP));
 TestTrue(TEXT("reward quest accepts"),RewardQ->AcceptQuest("quest_kepiting_bakau"));
 RewardQ->RecordCatch("KepitingBakau",3);int32 RewardXP=0;
 TestTrue(TEXT("claim applies rupiah"),RewardQ->ClaimQuestReward("quest_kepiting_bakau",Inventory,RewardXP));
 TestEqual(TEXT("reward credited once"),Inventory->MoneyRupiah,166000);
 TestEqual(TEXT("reward xp returned"),RewardXP,70);
 TestFalse(TEXT("reward cannot duplicate"),RewardQ->ClaimQuestReward("quest_kepiting_bakau",Inventory,RewardXP));
 auto* OverflowInventory=NewObject<USKInventoryComponent>();OverflowInventory->MoneyRupiah=MAX_int32;
 FSKCatchResult SaleCatch;SaleCatch.SpeciesId=TEXT("baung");SaleCatch.WeightKg=1.f;SaleCatch.ValueRupiah=100;
 OverflowInventory->AddCatch(SaleCatch);
 TestEqual(TEXT("overflowing catch sale rejected atomically"),OverflowInventory->SellAll(),0);
 TestEqual(TEXT("failed catch sale preserves inventory"),OverflowInventory->Catches.Num(),1);
 TestEqual(TEXT("failed catch sale preserves money"),OverflowInventory->MoneyRupiah,MAX_int32);
 auto* OverflowQ=NewObject<USKDialogueQuestComponent>();
 auto* FullWallet=NewObject<USKInventoryComponent>();FullWallet->MoneyRupiah=MAX_int32;
 OverflowQ->AcceptQuest("quest_baung_malam");OverflowQ->RecordCatch("baung",2);
 OverflowQ->ClaimQuest("quest_baung_malam",Rp,XP);
 OverflowQ->AcceptQuest("quest_kepiting_bakau");OverflowQ->RecordCatch("KepitingBakau",3);
 TestFalse(TEXT("overflowing reward rejected"),OverflowQ->ClaimQuestReward("quest_kepiting_bakau",FullWallet,RewardXP));
 TestEqual(TEXT("failed reward remains claimable"),(int32)OverflowQ->StateOf("quest_kepiting_bakau"),(int32)ESKDialogueQuestState::ReadyToClaim);
 auto* Steps=NewObject<USKDialogueQuestComponent>();
 FSKDialogueQuestObjective First;First.SpeciesId=TEXT("baung");First.RequiredCount=1;
 FSKDialogueQuestObjective Second;Second.SpeciesId=TEXT("jelawat");Second.RequiredCount=1;
 Steps->Quests[0].Objectives.Reset();Steps->Quests[0].Objectives.Add(First);Steps->Quests[0].Objectives.Add(Second);
 Steps->Quests[0].RequiredSpecies=First.SpeciesId;Steps->Quests[0].RequiredCount=2;
 TestTrue(TEXT("multi-step quest accepted"),Steps->AcceptQuest("quest_baung_malam"));
 TestEqual(TEXT("first objective progresses"),Steps->RecordCatch("baung"),1);
 TestEqual(TEXT("second objective requires matching species"),Steps->RecordCatch("baung"),0);
 TestEqual(TEXT("second objective progresses"),Steps->RecordCatch("jelawat"),1);
 TestEqual(TEXT("multi-step objective complete"),(int32)Steps->StateOf("quest_baung_malam"),(int32)ESKDialogueQuestState::ReadyToClaim);
 auto* Environment=NewObject<USKDialogueQuestComponent>();
 Environment->Quests[0].Objectives[0].MinRain01=0.5f;
 Environment->SetEnvironmentalConditions(0.25f,40.f);Environment->AcceptQuest("quest_baung_malam");
 TestEqual(TEXT("dry catch does not advance weather objective"),Environment->RecordCatch("baung"),0);
 Environment->SetEnvironmentalConditions(0.75f,40.f);
 TestEqual(TEXT("rain advances weather objective"),Environment->RecordCatch("baung"),1);
 auto* FlowQuest=NewObject<USKDialogueQuestComponent>();
 FlowQuest->Quests[0].Objectives[0].MinFlowSpeedCmPerSec=20.f;
 FlowQuest->SetEnvironmentalConditions(0.5f,10.f);FlowQuest->AcceptQuest("quest_baung_malam");
 TestEqual(TEXT("low flow blocks objective"),FlowQuest->RecordCatch("baung"),0);
 FlowQuest->SetEnvironmentalConditions(0.5f,30.f);
 TestEqual(TEXT("flow threshold advances objective"),FlowQuest->RecordCatch("baung"),1);
 auto* Normalized=NewObject<USKDialogueQuestComponent>();
 Normalized->Quests[0].RequiredSpecies=TEXT("kepiting_bakau");
 Normalized->Quests[0].Objectives[0].SpeciesId=TEXT("kepiting_bakau");
 Normalized->Quests[0].Objectives[0].RequiredCount=1;
 TestTrue(TEXT("normalized species quest accepted"),Normalized->AcceptQuest("quest_baung_malam"));
 TestEqual(TEXT("snake case JSON species matches catch id"),Normalized->RecordCatch("KepitingBakau"),1);
 const FString JsonQuest=TEXT("{\"quests\":[{\"id\":\"q\",\"title\":\"Uji\",\"giver\":\"npc\",\"species\":\"baung\",\"count\":1,\"reward_rupiah\":10,\"reward_xp\":2,\"prerequisites\":[],\"objectives\":[{\"species\":\"baung\",\"count\":1}],\"dialogue\":{\"offer\":\"Mulai\",\"progress\":\"Jalan\",\"complete\":\"Selesai\"}}]}");
 auto* DataQuest=NewObject<USKDialogueQuestComponent>();
 TestTrue(TEXT("quest JSON schema loads"),DataQuest->LoadQuestsJson(JsonQuest));
 TestEqual(TEXT("quest JSON replaces defaults"),DataQuest->Quests.Num(),1);
 TestTrue(TEXT("loaded quest can be accepted"),DataQuest->AcceptQuest(TEXT("q")));
 const int32 OriginalQuestCount=DataQuest->Quests.Num();
 TestFalse(TEXT("cyclic quest JSON rejected"),DataQuest->LoadQuestsJson(TEXT("{\"quests\":[{\"id\":\"a\",\"giver\":\"n\",\"species\":\"baung\",\"count\":1,\"reward_rupiah\":0,\"reward_xp\":0,\"prerequisites\":[\"b\"],\"dialogue\":{\"offer\":\"a\",\"progress\":\"a\",\"complete\":\"a\"}},{\"id\":\"b\",\"giver\":\"n\",\"species\":\"baung\",\"count\":1,\"reward_rupiah\":0,\"reward_xp\":0,\"prerequisites\":[\"a\"],\"dialogue\":{\"offer\":\"b\",\"progress\":\"b\",\"complete\":\"b\"}}]}")));
 TestEqual(TEXT("invalid quest JSON preserves fallback"),DataQuest->Quests.Num(),OriginalQuestCount);
 auto* Legacy=NewObject<USKDialogueQuestComponent>();
 FSKDialogueQuestObjective CrabFirst;CrabFirst.SpeciesId=TEXT("KepitingBakau");CrabFirst.RequiredCount=1;
 FSKDialogueQuestObjective CrabSecond;CrabSecond.SpeciesId=TEXT("KepitingBakau");CrabSecond.RequiredCount=2;
 Legacy->Quests[1].Objectives.Reset();Legacy->Quests[1].Objectives.Add(CrabFirst);Legacy->Quests[1].Objectives.Add(CrabSecond);
 TArray<FSKDialogueQuestSaveState> LegacyState=Legacy->GetSaveState();
 LegacyState[0].State=ESKDialogueQuestState::Completed;LegacyState[0].Progress=2;
 LegacyState[1].State=ESKDialogueQuestState::Active;LegacyState[1].Progress=2;
 auto* LegacyRestored=NewObject<USKDialogueQuestComponent>();
 LegacyRestored->Quests[1].Objectives.Reset();LegacyRestored->Quests[1].Objectives.Add(CrabFirst);LegacyRestored->Quests[1].Objectives.Add(CrabSecond);
 TestTrue(TEXT("legacy quest progress migrates across objectives"),LegacyRestored->RestoreSaveState(LegacyState,true));
 TestEqual(TEXT("legacy objective index migrates"),LegacyRestored->GetSaveState()[1].ObjectiveIndex,1);
 TestEqual(TEXT("legacy objective remainder migrates"),LegacyRestored->GetSaveState()[1].Progress,1);
 TestTrue(TEXT("tracker shows active objective"),!LegacyRestored->GetTrackerText().IsEmpty());
 auto* T=NewObject<USKTutorialComponent>();
 TestFalse(TEXT("wrong action"),T->ReportAction(ESKTutorialStep::Cast));
 TestTrue(TEXT("move"),T->ReportAction(ESKTutorialStep::Move));
 return true;}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSKStage8AnimGraphicsTest,"SungaiKalimantan.Stage8.AnimGraphicsBudget",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FSKStage8AnimGraphicsTest::RunTest(const FString&){
 auto* A=NewObject<USKAnimStateComponent>();
 TestEqual(TEXT("run"),(int32)A->UpdateCharacter(600,false,ESKCharacterAnimState::Idle),(int32)ESKCharacterAnimState::Run);
 TestEqual(TEXT("flee"),(int32)A->UpdateFauna(300,true,false,false,12),(int32)ESKFaunaAnimState::Flee);
 TestTrue(TEXT("low preset"),USKAndroidGraphicsSettings::ProfileFor(ESKGraphicsPreset::Low30).ResolutionScale<70.f);
 TestEqual(TEXT("hot recommend"),(int32)USKAndroidGraphicsSettings::RecommendFor(20,45),(int32)ESKGraphicsPreset::Low30);
 auto* B=NewObject<USKProfilingBudgetComponent>();
 TestTrue(TEXT("budget warning"),B->Evaluate(50,900,2000000,900).Num()>=3);
 TestTrue(TEXT("mesh budget"),USKProceduralMeshFactory::EstimatedTriangles(ESKProceduralAsset::RumahLanting)<=300);
 return true;}
