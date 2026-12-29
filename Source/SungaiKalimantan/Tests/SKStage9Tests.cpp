#include "Misc/AutomationTest.h"
#include "World/SKWorldExpansionComponent.h"
#include "World/SKSeasonWeatherComponent.h"
#include "Ecology/SKFaunaEcosystemComponent.h"
#include "Economy/SKToolShopUpgradeComponent.h"
#include "System/SKSaveIntegrityComponent.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSKStage9Test,"SungaiKalimantan.Stage9",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FSKStage9Test::RunTest(const FString& P){ USKWorldExpansionComponent* W=NewObject<USKWorldExpansionComponent>(); TestEqual(TEXT("branch"),W->BranchAt(FVector(0,20000,0)),FName(TEXT("AnakSungaiHulu"))); USKSeasonWeatherComponent* S=NewObject<USKSeasonWeatherComponent>(); S->AdvanceDay(10); TestTrue(TEXT("rain"),S->Rain01>0.5f); USKFaunaEcosystemComponent* F=NewObject<USKFaunaEcosystemComponent>(); TestEqual(TEXT("buaya"),F->Decide(TEXT("BuayaMuara"),100.f,false),FName(TEXT("Stalk"))); USKToolShopUpgradeComponent* T=NewObject<USKToolShopUpgradeComponent>(); int32 R=100000; TestTrue(TEXT("upgrade"),T->Upgrade(TEXT("PancingBambu"),R)); TestFalse(TEXT("unknown item rejected"),T->Upgrade(TEXT("TidakTerdaftar"),R)); T->Levels.Add(TEXT("PancingBambu"),5); TestEqual(TEXT("max level has no price"),T->Price(TEXT("PancingBambu")),0); USKSaveIntegrityComponent* I=NewObject<USKSaveIntegrityComponent>(); TestTrue(TEXT("save"),I->Verify(50000,3,9,I->Checksum(50000,3,9))); return true; }
