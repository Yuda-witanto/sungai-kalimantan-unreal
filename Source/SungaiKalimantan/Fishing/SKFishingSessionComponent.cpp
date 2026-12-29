#include "Fishing/SKFishingSessionComponent.h"
#include "Fishing/SKLineTensionComponent.h"
#include "Ecology/SKHabitatSpawnSubsystem.h"
#include "Hydro/SKRiverFlowFieldSubsystem.h"
#include "SKInventoryComponent.h"
#include "SKMarketComponent.h"
#include "Engine/World.h"
USKFishingSessionComponent::USKFishingSessionComponent(){PrimaryComponentTick.bCanEverTick=true;}
void USKFishingSessionComponent::SetPhase(ESKFishingPhase P){Phase=P;OnPhaseChanged.Broadcast(P);}
USKInventoryComponent* USKFishingSessionComponent::Inventory() const{return GetOwner()?GetOwner()->FindComponentByClass<USKInventoryComponent>():nullptr;}
struct FRow{FName Id;const TCHAR* Name;ESKCatchCategory Cat;float MinKg;float MaxKg;int32 Price;bool Rare;};
FSKCatchResult USKFishingSessionComponent::MakeCatch(FName SpeciesId,int32 Seed){
 static const FRow Rows[]={
  {TEXT("Jelawat"),TEXT("Ikan Jelawat"),ESKCatchCategory::Ikan,0.6f,3.2f,85000,false},
  {TEXT("Baung"),TEXT("Ikan Baung"),ESKCatchCategory::Ikan,0.4f,2.4f,65000,false},
  {TEXT("Patin"),TEXT("Patin Sungai"),ESKCatchCategory::Ikan,0.8f,4.5f,55000,false},
  {TEXT("Haruan"),TEXT("Haruan / Gabus"),ESKCatchCategory::Ikan,0.4f,1.8f,70000,false},
  {TEXT("Toman"),TEXT("Ikan Toman"),ESKCatchCategory::Ikan,1.2f,6.f,75000,true},
  {TEXT("Tapah"),TEXT("Ikan Tapah"),ESKCatchCategory::Ikan,1.f,8.f,120000,true},
  {TEXT("Arwana"),TEXT("Arwana Air Tawar"),ESKCatchCategory::Ikan,0.5f,2.f,500000,true},
  {TEXT("Seluang"),TEXT("Ikan Seluang"),ESKCatchCategory::Ikan,0.03f,0.14f,45000,false},
  {TEXT("UdangGalah"),TEXT("Udang Galah"),ESKCatchCategory::Udang,0.08f,0.42f,220000,false},
  {TEXT("KepitingBakau"),TEXT("Kepiting Bakau"),ESKCatchCategory::Kepiting,0.25f,1.1f,160000,false}};
 const FRow* Found=&Rows[1]; for(const FRow& R:Rows) if(R.Id==SpeciesId) Found=&R;
 FRandomStream Rng(Seed); FSKCatchResult C; C.SpeciesId=Found->Id;
 C.DisplayName=FText::FromString(Found->Name); C.Category=Found->Cat; C.bRare=Found->Rare;
 C.WeightKg=FMath::Lerp(Found->MinKg,Found->MaxKg,FMath::Pow(Rng.FRand(),1.6f));
 C.ValueRupiah=FMath::Max(500,FMath::RoundToInt(C.WeightKg*Found->Price/500.f)*500); return C;}
float USKFishingSessionComponent::BiteDelaySeconds(float HabitatWeight,float ActivityFactor){
 return FMath::Clamp(14.f/FMath::Max(HabitatWeight,0.05f)/FMath::Max(ActivityFactor,0.2f),2.5f,25.f);}
bool USKFishingSessionComponent::FightStep(float& DistanceM,float& Stamina01,float ReelIn,float TensionN,float MaxTensionN,float DeltaSeconds){
 if(TensionN>=MaxTensionN) return false;
 Stamina01=FMath::Clamp(Stamina01-DeltaSeconds*(0.04f+0.10f*ReelIn),0.f,1.f);
 DistanceM-=DeltaSeconds*(0.25f+1.5f*ReelIn)*(1.15f-Stamina01);
 DistanceM+=DeltaSeconds*0.35f*Stamina01; return DistanceM>1.2f;}
bool USKFishingSessionComponent::BeginCast(const FVector& TargetCm){
 if(Phase!=ESKFishingPhase::Idle&&Phase!=ESKFishingPhase::Caught&&Phase!=ESKFishingPhase::Escaped) return false;
 UWorld* World=GetWorld(); if(!World) return false;
 USKRiverFlowFieldSubsystem* River=World->GetSubsystem<USKRiverFlowFieldSubsystem>();
 if(River&&!River->SampleRiver(TargetCm).bInRiver) return false;
 BaitLocationCm=TargetCm; Timer=0.7f; ++CastCount; SetPhase(ESKFishingPhase::Casting); return true;}
bool USKFishingSessionComponent::Hook(){if(Phase!=ESKFishingPhase::Bite) return false;
 FishDistanceM=10.f; FishStamina01=1.f; Reel01=0.f;
 if(!Line&&GetOwner()){Line=NewObject<USKLineTensionComponent>(GetOwner());Line->RegisterComponent();}
 if(Line){Line->ResetLine(FishDistanceM);Line->FishMassKg=FMath::Max(PendingCatch.WeightKg,0.2f);}
 SetPhase(ESKFishingPhase::Fight); return true;}
void USKFishingSessionComponent::SetReelInput(float V){Reel01=FMath::Clamp(V,0.f,1.f);}
void USKFishingSessionComponent::Cancel(){Timer=0.f;SetPhase(ESKFishingPhase::Idle);}
int32 USKFishingSessionComponent::SellAllAtMarket(USKMarketComponent* Market){
 USKInventoryComponent* Inv=Inventory(); return Inv?Inv->SellAllAtMarket(Market):0;}
void USKFishingSessionComponent::TickComponent(float DeltaTime,ELevelTick TickType,FActorComponentTickFunction* ThisTickFunction){
 Super::TickComponent(DeltaTime,TickType,ThisTickFunction); UWorld* World=GetWorld(); if(!World) return;
 USKRiverFlowFieldSubsystem* River=World->GetSubsystem<USKRiverFlowFieldSubsystem>();
 USKHabitatSpawnSubsystem* Habitat=World->GetSubsystem<USKHabitatSpawnSubsystem>();
 switch(Phase){
 case ESKFishingPhase::Casting: Timer-=DeltaTime; if(Timer<=0.f){
   float Weight=1.f;
   if(Habitat){const FSKHabitatQuery Q=Habitat->QueryAt(BaitLocationCm,TimeOfDayHours,RainIntensity01,0.6f);
     for(float W:Habitat->ComputeWeights(Q)) Weight+=W;}
   Timer=BiteDelaySeconds(Weight,1.f); SetPhase(ESKFishingPhase::Drifting);} break;
 case ESKFishingPhase::Drifting:
   if(River) BaitLocationCm+=River->SampleRiver(BaitLocationCm).FlowVelocityCmPerSec*DeltaTime;
   Timer-=DeltaTime; if(Timer<=0.f){
     FName Species=TEXT("Baung");
     if(Habitat) Species=Habitat->PickSpecies(Habitat->QueryAt(BaitLocationCm,TimeOfDayHours,RainIntensity01,0.6f),SessionSeed+CastCount*7919);
     PendingCatch=MakeCatch(Species,SessionSeed+CastCount*104729); Timer=1.4f; SetPhase(ESKFishingPhase::Bite);} break;
 case ESKFishingPhase::Bite: Timer-=DeltaTime; if(Timer<=0.f){SetPhase(ESKFishingPhase::Escaped);OnSessionEscaped.Broadcast();} break;
 case ESKFishingPhase::Fight:{
   const FVector RodTip=GetOwner()?GetOwner()->GetActorLocation()+FVector(0,0,180):FVector::ZeroVector;
   const FVector Flow=River?River->SampleRiver(BaitLocationCm).FlowVelocityCmPerSec:FVector::ZeroVector;
   const float Pull=18.f+45.f*FishStamina01*FMath::Max(PendingCatch.WeightKg,0.3f);
   const float Tension=Line?Line->SimulateStep(DeltaTime,RodTip,BaitLocationCm,Pull,Flow):Pull;
   if(Line&&Line->bLineBroken){SetPhase(ESKFishingPhase::Escaped);OnSessionEscaped.Broadcast();break;}
   if(!FightStep(FishDistanceM,FishStamina01,Reel01,Tension,Line?Line->MaxTensionN:90.f,DeltaTime)){
     if(USKInventoryComponent* Inv=Inventory()) Inv->AddCatch(PendingCatch);
     SetPhase(ESKFishingPhase::Caught); OnSessionCaught.Broadcast(PendingCatch);}
   else if(GetOwner()){FVector Dir=BaitLocationCm-RodTip;Dir.Z=0;Dir.Normalize();
     BaitLocationCm=RodTip+Dir*FishDistanceM*100.f;} } break;
 default: break;}}
