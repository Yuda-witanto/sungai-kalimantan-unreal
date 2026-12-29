#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "SKCraftingComponent.h"
#include "SKCharacterStatsComponent.h"
#include "Economy/SKToolShopUpgradeComponent.h"
#include "Ecology/SKRiverConservationComponent.h"
#include "Fishing/SKFishingSessionComponent.h"
#include "SKSaveGame.h"
#include "SKSaveManagerComponent.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSKStage15CraftingQueueTest,
 "SungaiKalimantan.Stage15.CraftingQueue",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)

bool FSKStage15CraftingQueueTest::RunTest(const FString&)
{
 const FString Json=TEXT("[{\"id\":\"umpan\",\"name\":\"Umpan\",\"ingredients\":{\"Rotan\":2},")
  TEXT("\"output\":{\"item\":\"UmpanCacing\",\"count\":3},\"seconds\":1,\"level\":1}]");
 USKCraftingComponent* Crafting=NewObject<USKCraftingComponent>();
 TestTrue(TEXT("recipe JSON loads"),Crafting->LoadRecipesJson(Json));
 Crafting->AddMaterial(ESKMaterial::Rotan,2);
 TestTrue(TEXT("recipe reserves required material"),Crafting->QueueRecipe(TEXT("umpan"),1));
 TestEqual(TEXT("reserved material cannot be spent twice"),Crafting->Materials.FindRef(ESKMaterial::Rotan),0);
 TestFalse(TEXT("duplicate queue request is rejected without materials"),Crafting->QueueRecipe(TEXT("umpan"),1));
 Crafting->TickComponent(1.f,LEVELTICK_All,nullptr);
 TestEqual(TEXT("completed output is granted once"),Crafting->ItemCount(TEXT("UmpanCacing")),3);
 Crafting->AddMaterial(ESKMaterial::Rotan,2);
 TestTrue(TEXT("second job starts"),Crafting->QueueRecipe(TEXT("umpan"),1));
 Crafting->CancelCrafting();
 TestEqual(TEXT("cancellation refunds reserved material"),Crafting->Materials.FindRef(ESKMaterial::Rotan),2);
 TestFalse(TEXT("invalid recipe update is rejected"),Crafting->LoadRecipesJson(TEXT("[]")));
 TestTrue(TEXT("failed load preserves last valid recipe"),Crafting->Recipes.Contains(TEXT("umpan")));

 TMap<ESKMaterial,int32> Materials;TMap<FName,int32> Items;TArray<FName> Queue;
 FName Active;float Remaining=0.f;
 Crafting->AddMaterial(ESKMaterial::Bambu,1);
 Crafting->ExportState(Materials,Items,Queue,Active,Remaining);
 USKCraftingComponent* Restored=NewObject<USKCraftingComponent>();
 Restored->LoadRecipesJson(Json);
 TestTrue(TEXT("crafting state restores atomically"),Restored->RestoreState(Materials,Items,Queue,Active,Remaining));
 TestEqual(TEXT("crafted inventory survives restore"),Restored->ItemCount(TEXT("UmpanCacing")),3);
 return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSKStage15UpgradeTest,
 "SungaiKalimantan.Stage15.BoatUpgrade",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)

bool FSKStage15UpgradeTest::RunTest(const FString&)
{
 const FString Json=TEXT("{\"max_level\":3,\"upgrades\":[")
  TEXT("{\"id\":\"Lambung\",\"base_cost\":100,\"prerequisite\":null,\"speed\":0,\"current_resistance\":0.1,")
  TEXT("\"capacity_kg\":20,\"durability\":0.1,\"fuel_efficiency\":0,\"light\":0,\"net_capacity\":0},")
  TEXT("{\"id\":\"Mesin\",\"base_cost\":200,\"prerequisite\":\"Lambung\",\"speed\":0.1,\"current_resistance\":0,")
  TEXT("\"capacity_kg\":0,\"durability\":0,\"fuel_efficiency\":0.1,\"light\":0,\"net_capacity\":0}]}");
 USKToolShopUpgradeComponent* Upgrades=NewObject<USKToolShopUpgradeComponent>();
 TestTrue(TEXT("upgrade data loads"),Upgrades->LoadUpgradeDataJson(Json));
 int32 Money=1000;
 TestFalse(TEXT("upgrade prerequisite blocks purchase"),Upgrades->Upgrade(TEXT("Mesin"),Money));
 TestTrue(TEXT("hull upgrade is affordable"),Upgrades->Upgrade(TEXT("Lambung"),Money));
 TestTrue(TEXT("dependent engine upgrade unlocks"),Upgrades->Upgrade(TEXT("Mesin"),Money));
 const FSKBoatUpgradeEffects Effects=Upgrades->BoatEffects();
 TestTrue(TEXT("boat upgrade improves current resistance"),Effects.CurrentResistance>0.f);
 TestTrue(TEXT("boat upgrade improves speed"),Effects.Speed>0.f);
 TestEqual(TEXT("price rises with level"),Upgrades->Price(TEXT("Lambung")),400);
 TestEqual(TEXT("failed purchases do not charge"),Money,700);
 return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSKStage15ConservationTest,
 "SungaiKalimantan.Stage15.ConservationAndNeeds",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)

bool FSKStage15ConservationTest::RunTest(const FString&)
{
 const FString Json=TEXT("{\"regions\":[{\"id\":\"MuaraBakau\",\"water_quality\":40,\"trash\":2}],")
  TEXT("\"actions\":[{\"id\":\"angkat_sampah\",\"cost\":0,\"quality_gain\":2,\"reputation\":2},")
  TEXT("{\"id\":\"tanam_bakau\",\"cost\":1,\"item\":\"bibit_bakau\",\"quality_gain\":3,\"reputation\":3},")
  TEXT("{\"id\":\"tanam_pohon\",\"cost\":1,\"item\":\"bibit_pohon\",\"quality_gain\":1,\"reputation\":1}],")
  TEXT("\"quality_effects\":{\"fish_activity_min\":0.75,\"fish_activity_max\":1.25,\"price_bonus_max\":0.15}}");
 USKRiverConservationComponent* Conservation=NewObject<USKRiverConservationComponent>();
 TestTrue(TEXT("conservation data loads"),Conservation->LoadConservationJson(Json));
 TestTrue(TEXT("trash can be collected without currency"),Conservation->CollectTrash(TEXT("MuaraBakau"),TEXT("trash-01")));
 TestFalse(TEXT("duplicate conservation event is rejected"),Conservation->CollectTrash(TEXT("MuaraBakau"),TEXT("trash-01")));
 TestTrue(TEXT("cleaner water improves activity"),Conservation->FishActivityMultiplier(TEXT("MuaraBakau"))>0.95f);
 TMap<FName,float> Quality;TMap<FName,int32> Trash,Planted;TSet<FName> Events;int32 Collected=0,Trees=0;
 Conservation->ExportState(Quality,Trash,Planted,Events,Collected,Trees);
 USKRiverConservationComponent* Restored=NewObject<USKRiverConservationComponent>();
 Restored->LoadConservationJson(Json);
 TestTrue(TEXT("conservation state validates for save load"),Restored->RestoreState(Quality,Trash,Planted,Events,Collected,Trees));
 TestEqual(TEXT("remaining trash survives save load"),Restored->WaterQuality(TEXT("MuaraBakau")),42.f);
 USKCharacterStatsComponent* Stats=NewObject<USKCharacterStatsComponent>();
 Stats->TickSurvival(60.f,false);
 TestTrue(TEXT("casual hunger drain is bounded"),Stats->Stats.Hunger>99.f);
 TestTrue(TEXT("restores needs through meal"),Stats->EatMeal());
 Stats->Stats.Stamina=50.f;
 Stats->SetRestingAtDock(true);Stats->TickSurvival(60.f,false);
 TestEqual(TEXT("dock rest restores stamina"),Stats->Stats.Stamina,75.f);
 return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSKStage15FishingTouchTest,
 "SungaiKalimantan.Stage15.FishingTouchAndData",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)

bool FSKStage15FishingTouchTest::RunTest(const FString&)
{
 const FString Species=TEXT("[{\"id\":\"Baung\",\"name\":\"Ikan Baung\",\"category\":\"ikan\",")
  TEXT("\"minWeightKg\":0.4,\"maxWeightKg\":2.4,\"pricePerKg\":65000,\"rare\":false}]");
 const FString Spots=TEXT("{\"spots\":[{\"id\":\"Lubuk\",\"region\":\"SungaiUtama\",")
  TEXT("\"species\":[\"Baung\"],\"hours\":[17,23],\"rain\":[0,1],\"activity\":1.2}]}");
 USKFishingSessionComponent* Fishing=NewObject<USKFishingSessionComponent>();
 TestTrue(TEXT("species catalogue loads"),Fishing->LoadSpeciesJson(Species));
 TestTrue(TEXT("region and time fishing spots load"),Fishing->LoadFishingSpotsJson(Spots));
 Fishing->Phase=ESKFishingPhase::Bite;
 TestFalse(TEXT("mistimed touch does not hook"),Fishing->HookAtTiming(0.1f));
 TestEqual(TEXT("failed timing keeps bite available"),static_cast<uint8>(Fishing->Phase),static_cast<uint8>(ESKFishingPhase::Bite));
 TestTrue(TEXT("correct touch timing hooks"),Fishing->HookAtTiming(0.5f));
 TestEqual(TEXT("new save schema is v11"),NewObject<USKSaveGame>()->SaveVersion,11);
 TestFalse(TEXT("unsupported future save remains rejected"),USKSaveManagerComponent::IsValidSaveVersion(12));
 return true;
}
#endif
