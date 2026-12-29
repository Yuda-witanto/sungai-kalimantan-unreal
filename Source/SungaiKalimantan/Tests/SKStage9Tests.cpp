#include "Misc/AutomationTest.h"
#include "World/SKWorldExpansionComponent.h"
#include "World/SKSeasonWeatherComponent.h"
#include "Ecology/SKFaunaEcosystemComponent.h"
#include "Economy/SKToolShopUpgradeComponent.h"
#include "System/SKSaveIntegrityComponent.h"
#include "SKMarketComponent.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSKStage9Test,"SungaiKalimantan.Stage9",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FSKStage9Test::RunTest(const FString& P){ USKWorldExpansionComponent* W=NewObject<USKWorldExpansionComponent>(); TestEqual(TEXT("branch"),W->BranchAt(FVector(0,20000,0)),FName(TEXT("AnakSungaiHulu"))); TestEqual(TEXT("main fallback"),W->BranchAt(FVector::ZeroVector),FName(TEXT("SungaiUtama"))); TestEqual(TEXT("configured travel time"),W->TravelMinutes(TEXT("SungaiUtama"),TEXT("RawaGambut")),14.f); FSKWorldBranchRegion Custom;Custom.Id=TEXT("CabangUji");Custom.bBoundX=true;Custom.MinCm.X=100.f;Custom.MaxCm.X=900.f;Custom.TravelMinutesFromMain=7.f;W->BranchRegions.Add(Custom);TestEqual(TEXT("editable region"),W->BranchAt(FVector(500,0,0)),FName(TEXT("CabangUji")));TestEqual(TEXT("editable travel time"),W->TravelMinutes(TEXT("SungaiUtama"),TEXT("CabangUji")),7.f); USKSeasonWeatherComponent* S=NewObject<USKSeasonWeatherComponent>(); S->AdvanceDay(10); TestTrue(TEXT("rain"),S->Rain01>0.5f); USKFaunaEcosystemComponent* F=NewObject<USKFaunaEcosystemComponent>(); TestEqual(TEXT("buaya"),F->Decide(TEXT("BuayaMuara"),100.f,false),FName(TEXT("Stalk"))); USKToolShopUpgradeComponent* T=NewObject<USKToolShopUpgradeComponent>(); int32 R=100000; TestTrue(TEXT("upgrade"),T->Upgrade(TEXT("PancingBambu"),R)); TestFalse(TEXT("unknown item rejected"),T->Upgrade(TEXT("TidakTerdaftar"),R)); T->Levels.Add(TEXT("PancingBambu"),5); TestEqual(TEXT("max level has no price"),T->Price(TEXT("PancingBambu")),0); auto* Market=NewObject<USKMarketComponent>(); FSKCatchResult Catch; Catch.SpeciesId=TEXT("baung"); Catch.ValueRupiah=1000; Market->DemandBySpecies.Add(Catch.SpeciesId,1.5f); TestEqual(TEXT("demand quote"),Market->QuoteCatch(Catch),1500); Market->DemandBySpecies.Add(Catch.SpeciesId,-1.f); TestEqual(TEXT("negative demand rejected"),Market->QuoteCatch(Catch),0); Market->DemandBySpecies.Add(Catch.SpeciesId,1.e20f); TestEqual(TEXT("quote saturates"),Market->QuoteCatch(Catch),MAX_int32); Market->AdvanceMarket(2.f); TestTrue(TEXT("market input clamped"),Market->BaseMultiplier<=1.25f); USKSaveIntegrityComponent* I=NewObject<USKSaveIntegrityComponent>(); TestTrue(TEXT("save"),I->Verify(50000,3,9,I->Checksum(50000,3,9)));
auto* Shop=NewObject<USKMarketComponent>();auto* Wallet=NewObject<USKInventoryComponent>();Wallet->MoneyRupiah=5000;
TestTrue(TEXT("buy is atomic"),Shop->BuyItem(TEXT("umpan_cacing"),2,Wallet));
TestEqual(TEXT("buy debits wallet"),Wallet->MoneyRupiah,0);TestEqual(TEXT("buy adds goods"),Wallet->GetGoodCount(TEXT("umpan_cacing")),2);
TestEqual(TEXT("buy removes stock"),Shop->Catalog.FindChecked(TEXT("umpan_cacing")).Stock,38);
const int32 StockBefore=Shop->Catalog.FindChecked(TEXT("umpan_cacing")).Stock;
TestFalse(TEXT("insufficient funds rejected"),Shop->BuyItem(TEXT("umpan_cacing"),1,Wallet));
TestEqual(TEXT("failed buy preserves stock"),Shop->Catalog.FindChecked(TEXT("umpan_cacing")).Stock,StockBefore);
TestEqual(TEXT("failed buy preserves goods"),Wallet->GetGoodCount(TEXT("umpan_cacing")),2);
TestTrue(TEXT("sell restores stock and credits wallet"),Shop->SellItem(TEXT("umpan_cacing"),1,Wallet));
TestEqual(TEXT("sell credits wallet"),Wallet->MoneyRupiah,2500);TestEqual(TEXT("sell consumes goods"),Wallet->GetGoodCount(TEXT("umpan_cacing")),1);
TestTrue(TEXT("weather-flow price deterministic"),FMath::IsNearlyEqual(USKMarketComponent::ComputeEnvironmentalMultiplier(1.f,0.f),1.12f));
TestTrue(TEXT("invalid catalog leaves fallback"),!Shop->LoadCatalogJson(TEXT("{\"items\":[{\"id\":\"bad\"}]}"))&&Shop->Catalog.Contains(TEXT("umpan_cacing")));
return true; }
