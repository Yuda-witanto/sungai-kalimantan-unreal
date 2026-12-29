#include "SKBubuComponent.h"
#include "Fishing/SKFishingSessionComponent.h"
#include "Hydro/SKRiverFlowFieldSubsystem.h"
#include "SKInventoryComponent.h"
#include "Engine/World.h"
USKBubuComponent::USKBubuComponent(){PrimaryComponentTick.bCanEverTick=true;}
void USKBubuComponent::TickComponent(float DeltaTime,ELevelTick TickType,FActorComponentTickFunction* ThisTickFunction){
 Super::TickComponent(DeltaTime,TickType,ThisTickFunction); for(FSKPlacedBubu& B:Placed)B.SoakSeconds+=DeltaTime;}
float USKBubuComponent::BubuSuitability(float DepthCm,float DistanceToBankCm,float FlowCmPerSec){
 const float Edge=FMath::Exp(-FMath::Square((DistanceToBankCm+150.f)/350.f));
 const float Depth=FMath::Clamp(DepthCm/220.f,0.f,1.f);
 const float Calm=FMath::Clamp(1.f-FlowCmPerSec/120.f,0.f,1.f);
 return FMath::Clamp(0.45f*Edge+0.35f*Depth+0.20f*Calm,0.f,1.f);}
bool USKBubuComponent::PlaceBubuAt(const FVector& TargetCm){
 if(Placed.Num()>=MaxBubu||!GetWorld())return false;
 USKRiverFlowFieldSubsystem* River=GetWorld()->GetSubsystem<USKRiverFlowFieldSubsystem>();
 const FSKRiverSample S=River?River->SampleRiver(TargetCm):FSKRiverSample();
 if(River&&!S.bInRiver)return false;
 FSKPlacedBubu B;B.LocationCm=TargetCm;B.DepthCm=S.DepthCm;B.DistanceToBankCm=S.DistanceToBankCm;Placed.Add(B);return true;}
bool USKBubuComponent::CanRestorePlaced(const TArray<FSKPlacedBubu>& Saved)const{
 if(MaxBubu<0||Saved.Num()>MaxBubu)return false;
 for(const FSKPlacedBubu& B:Saved)
  if(!FMath::IsFinite(B.LocationCm.X)||!FMath::IsFinite(B.LocationCm.Y)||!FMath::IsFinite(B.LocationCm.Z)||
     !FMath::IsFinite(B.SoakSeconds)||B.SoakSeconds<0.f||
     !FMath::IsFinite(B.DepthCm)||B.DepthCm<0.f||!FMath::IsFinite(B.DistanceToBankCm))return false;
 return true;
}
bool USKBubuComponent::RestorePlaced(const TArray<FSKPlacedBubu>& Saved){
 if(!CanRestorePlaced(Saved))return false;
 Placed=Saved;return true;
}
TArray<FSKCatchResult> USKBubuComponent::CollectNearest(const FVector& PlayerCm,USKInventoryComponent* Inventory,int32 Seed){
 TArray<FSKCatchResult> Loot; int32 Best=INDEX_NONE; float BestDist=1200.f;
 for(int32 i=0;i<Placed.Num();++i){const float D=FVector::Dist(PlayerCm,Placed[i].LocationCm);
  if(Placed[i].SoakSeconds>=MatureSeconds&&D<BestDist){BestDist=D;Best=i;}}
 if(Best==INDEX_NONE)return Loot;
 const FSKPlacedBubu B=Placed[Best]; Placed.RemoveAt(Best);
 const float Suit=BubuSuitability(B.DepthCm,B.DistanceToBankCm,20.f);
 const int32 Count=FMath::Clamp(1+FMath::RoundToInt(Suit*2.f),1,3);
 for(int32 i=0;i<Count;++i){
  const FName Species=(B.DistanceToBankCm>-250.f&&i==0)?FName(TEXT("KepitingBakau")):FName(TEXT("UdangGalah"));
  FSKCatchResult C=USKFishingSessionComponent::MakeCatch(Species,Seed+i*613);
  Loot.Add(C); if(Inventory)Inventory->AddCatch(C);} return Loot;}
