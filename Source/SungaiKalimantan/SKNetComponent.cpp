#include "SKNetComponent.h"
#include "Fishing/SKFishingSessionComponent.h"
#include "Ecology/SKHabitatSpawnSubsystem.h"
#include "Hydro/SKRiverFlowFieldSubsystem.h"
#include "SKInventoryComponent.h"
#include "Engine/World.h"
int32 USKNetComponent::NetCatchCount(float DepthCm,float FlowCmPerSec,float HabitatWeight){
 if(DepthCm<25.f||FlowCmPerSec>110.f) return 0;
 return FMath::Clamp(FMath::RoundToInt(1.f+HabitatWeight*0.08f-FlowCmPerSec*0.012f),1,6);}
TArray<FSKCatchResult> USKNetComponent::ThrowNetAt(const FVector& TargetCm,USKInventoryComponent* Inventory,int32 Seed){
 TArray<FSKCatchResult> Loot; UWorld* World=GetWorld(); if(!World) return Loot;
 USKRiverFlowFieldSubsystem* River=World->GetSubsystem<USKRiverFlowFieldSubsystem>();
 USKHabitatSpawnSubsystem* Habitat=World->GetSubsystem<USKHabitatSpawnSubsystem>();
 const FSKRiverSample S=River?River->SampleRiver(TargetCm):FSKRiverSample();
 if(River&&!S.bInRiver) return Loot;
 float Weight=1.f; FSKHabitatQuery Q;
 if(Habitat){Q=Habitat->QueryAt(TargetCm,TimeOfDayHours,0.f,0.6f);for(float W:Habitat->ComputeWeights(Q))Weight+=W;}
 const int32 BaseCount=NetCatchCount(S.DepthCm,S.FlowVelocityCmPerSec.Size2D(),Weight);
 const int32 Count=BaseCount<=0?0:FMath::Clamp(BaseCount+FMath::Clamp(BonusCatchCapacity,0,2),1,8);
 for(int32 i=0;i<Count;++i){FName Species=Habitat?Habitat->PickSpecies(Q,Seed+i*131):FName(TEXT("Seluang"));
  FSKCatchResult C=USKFishingSessionComponent::MakeCatch(Species,Seed+i*977);
  C.WeightKg*=0.45f; C.ValueRupiah=FMath::Max(500,FMath::RoundToInt(C.ValueRupiah*0.45f/500.f)*500);
  Loot.Add(C); if(Inventory)Inventory->AddCatch(C);} return Loot;}
