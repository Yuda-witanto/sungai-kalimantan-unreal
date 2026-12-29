#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "Fishing/SKFishingSessionComponent.h"
#include "SKNetComponent.h"
#include "SKBubuComponent.h"
#include "SKFishingComponent.h"
#include "SKSaveManagerComponent.h"
#include "SKSaveGame.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSKFishingSessionTest,"SungaiKalimantan.Fishing.SessionCycle",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FSKFishingSessionTest::RunTest(const FString&){
 const FSKCatchResult A=USKFishingSessionComponent::MakeCatch(TEXT("Baung"),42);
 const FSKCatchResult B=USKFishingSessionComponent::MakeCatch(TEXT("Baung"),42);
 TestEqual(TEXT("catch deterministik"),A.WeightKg,B.WeightKg);
 TestTrue(TEXT("nilai positif"),A.ValueRupiah>=500);
 TestTrue(TEXT("habitat bagus bite lebih cepat"),
  USKFishingSessionComponent::BiteDelaySeconds(5.f,1.f)<USKFishingSessionComponent::BiteDelaySeconds(0.2f,1.f));
 float Dist=10.f,Stam=1.f; bool Alive=true;
 for(int32 i=0;i<600&&Alive;++i) Alive=USKFishingSessionComponent::FightStep(Dist,Stam,0.8f,30.f,90.f,1.f/60.f);
 TestFalse(TEXT("fight selesai tertangkap"),Alive);
 float D2=10.f,S2=1.f;
 TestFalse(TEXT("tension maks = putus"),USKFishingSessionComponent::FightStep(D2,S2,1.f,90.f,90.f,0.016f));
 return true;}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSKNetBubuSaveTest,"SungaiKalimantan.Fishing.NetBubuSave",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FSKNetBubuSaveTest::RunTest(const FString&){
 TestEqual(TEXT("jala arus deras kosong"),USKNetComponent::NetCatchCount(200.f,130.f,20.f),0);
 TestTrue(TEXT("jala tenang dapat ikan"),USKNetComponent::NetCatchCount(200.f,20.f,20.f)>0);
 TestTrue(TEXT("bubu tepian lebih cocok"),
  USKBubuComponent::BubuSuitability(150.f,-150.f,10.f)>USKBubuComponent::BubuSuitability(150.f,-900.f,90.f));
 TestTrue(TEXT("save v7 valid"),USKSaveManagerComponent::IsValidSaveVersion(7));
 TestTrue(TEXT("save v8 valid"),USKSaveManagerComponent::IsValidSaveVersion(8));
 TestTrue(TEXT("save v9 valid"),USKSaveManagerComponent::IsValidSaveVersion(9));
 TestTrue(TEXT("save v12 valid"),USKSaveManagerComponent::IsValidSaveVersion(12));
 TestTrue(TEXT("save v11 valid"),USKSaveManagerComponent::IsValidSaveVersion(11));
 TestFalse(TEXT("save masa depan ditolak"),USKSaveManagerComponent::IsValidSaveVersion(99));
 TestEqual(TEXT("save baru memakai versi 12"),NewObject<USKSaveGame>()->SaveVersion,12);
 auto* Fishing=NewObject<USKFishingComponent>();
 Fishing->RestoreToolForLoad(ESKTool::Jala);
 TestEqual(TEXT("load restores selected tool"),(int32)Fishing->CurrentTool,(int32)ESKTool::Jala);
 auto* Bubu=NewObject<USKBubuComponent>();
 FSKPlacedBubu Placement;Placement.LocationCm=FVector(100,200,0);Placement.SoakSeconds=45.f;
 TArray<FSKPlacedBubu> Placements;Placements.Add(Placement);
 TestTrue(TEXT("load restores exact bubu state"),Bubu->RestorePlaced(Placements));
 TestEqual(TEXT("bubu soak time restored"),Bubu->Placed[0].SoakSeconds,45.f);
 Placements[0].SoakSeconds=-1.f;
 TestFalse(TEXT("invalid bubu state rejected"),Bubu->RestorePlaced(Placements));
 TestEqual(TEXT("failed bubu restore preserves state"),Bubu->Placed[0].SoakSeconds,45.f);
 return true;}
#endif
