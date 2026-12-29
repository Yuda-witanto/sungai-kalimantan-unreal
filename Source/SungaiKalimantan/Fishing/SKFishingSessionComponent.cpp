#include "Fishing/SKFishingSessionComponent.h"
#include "Fishing/SKLineTensionComponent.h"
#include "Ecology/SKHabitatSpawnSubsystem.h"
#include "Hydro/SKRiverFlowFieldSubsystem.h"
#include "SKInventoryComponent.h"
#include "SKMarketComponent.h"
#include "World/SKWorldExpansionComponent.h"
#include "Ecology/SKRiverConservationComponent.h"
#include "System/SKPhotoEncyclopediaAchievementComponent.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "Dom/JsonObject.h"
#include "Dom/JsonValue.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "System/SKRuntimeDataSubsystem.h"
#include "SKDayWeatherManager.h"
#include "EngineUtils.h"
USKFishingSessionComponent::USKFishingSessionComponent(){PrimaryComponentTick.bCanEverTick=true;}
void USKFishingSessionComponent::BeginPlay()
{
 Super::BeginPlay();
 if(UWorld* World=GetWorld())
  for(TActorIterator<ASKDayWeatherManager> It(World);It;++It){DayWeatherManager=*It;break;}
 if(UGameInstance* GameInstance=GetWorld()?GetWorld()->GetGameInstance():nullptr)
  if(const USKRuntimeDataSubsystem* Data=GameInstance->GetSubsystem<USKRuntimeDataSubsystem>())
  {
   FString Json;
   if(Data->GetDocument(TEXT("species"),Json))LoadSpeciesJson(Json);
   if(Data->GetDocument(TEXT("fishing_spots"),Json))LoadFishingSpotsJson(Json);
  }
}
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
 return HookAtTiming(0.5f);}
bool USKFishingSessionComponent::HookAtTiming(float Timing01)
{
 if(Phase!=ESKFishingPhase::Bite||!FMath::IsFinite(Timing01)||Timing01<0.f||Timing01>1.f||
    !FMath::IsFinite(HookWindowStart)||!FMath::IsFinite(HookWindowEnd)||
    HookWindowStart<0.f||HookWindowEnd>1.f||HookWindowStart>HookWindowEnd||
    Timing01<HookWindowStart||Timing01>HookWindowEnd)return false;
 FishDistanceM=10.f; FishStamina01=1.f; Reel01=0.f;
 if(!Line&&GetOwner()){Line=NewObject<USKLineTensionComponent>(GetOwner());Line->RegisterComponent();}
 if(Line){Line->ResetLine(FishDistanceM);Line->FishMassKg=FMath::Max(PendingCatch.WeightKg,0.2f);}
 SetPhase(ESKFishingPhase::Fight); return true;}
void USKFishingSessionComponent::SetReleaseNextCatch(bool bRelease){bReleaseNextCatch=bRelease;}
float USKFishingSessionComponent::HookTiming01() const{return FMath::Clamp(BiteElapsed/1.4f,0.f,1.f);}
void USKFishingSessionComponent::SetReelInput(float V){Reel01=FMath::Clamp(V,0.f,1.f);}
void USKFishingSessionComponent::Cancel(){Timer=0.f;SetPhase(ESKFishingPhase::Idle);}
int32 USKFishingSessionComponent::SellAllAtMarket(USKMarketComponent* Market){
 USKInventoryComponent* Inv=Inventory(); return Inv?Inv->SellAllAtMarket(Market):0;}
void USKFishingSessionComponent::TickComponent(float DeltaTime,ELevelTick TickType,FActorComponentTickFunction* ThisTickFunction){
 Super::TickComponent(DeltaTime,TickType,ThisTickFunction); UWorld* World=GetWorld(); if(!World) return;
 if(DayWeatherManager)
 {
  TimeOfDayHours=FMath::Fmod(FMath::Max(DayWeatherManager->DayMinutes,0.f)/60.f,24.f);
  RainIntensity01=DayWeatherManager->Weather==ESKWeather::Hujan?0.7f:
   (DayWeatherManager->Weather==ESKWeather::HujanLebat?1.f:0.f);
 }
 USKRiverFlowFieldSubsystem* River=World->GetSubsystem<USKRiverFlowFieldSubsystem>();
 USKHabitatSpawnSubsystem* Habitat=World->GetSubsystem<USKHabitatSpawnSubsystem>();
 switch(Phase){
 case ESKFishingPhase::Casting: Timer-=DeltaTime; if(Timer<=0.f){
   float Weight=1.f;
   if(Habitat){const FSKHabitatQuery Q=Habitat->QueryAt(BaitLocationCm,TimeOfDayHours,RainIntensity01,0.6f);
     for(float W:Habitat->ComputeWeights(Q)) Weight+=W;}
    if(const USKWorldExpansionComponent* Expansion=GetOwner()?GetOwner()->FindComponentByClass<USKWorldExpansionComponent>():nullptr)
    {
     const FName Region=Expansion->BranchAt(BaitLocationCm);
     for(const FSKFishingSpotDefinition& Spot:FishingSpots)
      if(Spot.Region==Region&&TimeOfDayHours>=Spot.Hours.X&&TimeOfDayHours<=Spot.Hours.Y&&
         RainIntensity01>=Spot.Rain.X&&RainIntensity01<=Spot.Rain.Y)
      {Weight*=Spot.Activity;break;}
    }
   if(const USKWorldExpansionComponent* Expansion=GetOwner()?GetOwner()->FindComponentByClass<USKWorldExpansionComponent>():nullptr)
    if(const USKRiverConservationComponent* Conservation=GetOwner()->FindComponentByClass<USKRiverConservationComponent>())
     Weight*=Conservation->FishActivityMultiplier(Expansion->BranchAt(BaitLocationCm));
   Timer=BiteDelaySeconds(Weight,DayWeatherManager?DayWeatherManager->GetActivityFactor():1.f);
   SetPhase(ESKFishingPhase::Drifting);} break;
 case ESKFishingPhase::Drifting:
   if(River) BaitLocationCm+=River->SampleRiver(BaitLocationCm).FlowVelocityCmPerSec*DeltaTime;
   Timer-=DeltaTime; if(Timer<=0.f){
     FName Species=TEXT("Baung");
     const FSKHabitatQuery Query=Habitat?Habitat->QueryAt(BaitLocationCm,TimeOfDayHours,RainIntensity01,0.6f):FSKHabitatQuery();
     if(Habitat)Species=Habitat->PickSpecies(Query,SessionSeed+CastCount*7919);
     if(const USKWorldExpansionComponent* Expansion=GetOwner()?GetOwner()->FindComponentByClass<USKWorldExpansionComponent>():nullptr)
     {
      const FName Region=Expansion->BranchAt(BaitLocationCm);
      for(const FSKFishingSpotDefinition& Spot:FishingSpots)
       if(Spot.Region==Region&&TimeOfDayHours>=Spot.Hours.X&&TimeOfDayHours<=Spot.Hours.Y&&
          RainIntensity01>=Spot.Rain.X&&RainIntensity01<=Spot.Rain.Y)
       {Species=PickSpotSpecies(Spot,Query,SessionSeed+CastCount*7919,Habitat);break;}
     }
     PendingCatch=MakeConfiguredCatch(Species,SessionSeed+CastCount*104729); Timer=1.4f;BiteElapsed=0.f;SetPhase(ESKFishingPhase::Bite);} break;
 case ESKFishingPhase::Bite: Timer-=DeltaTime;BiteElapsed+=DeltaTime;if(Timer<=0.f){SetPhase(ESKFishingPhase::Escaped);OnSessionEscaped.Broadcast();} break;
 case ESKFishingPhase::Fight:{
   const FVector RodTip=GetOwner()?GetOwner()->GetActorLocation()+FVector(0,0,180):FVector::ZeroVector;
   const FVector Flow=River?River->SampleRiver(BaitLocationCm).FlowVelocityCmPerSec:FVector::ZeroVector;
   const float Pull=18.f+45.f*FishStamina01*FMath::Max(PendingCatch.WeightKg,0.3f);
   const float Tension=Line?Line->SimulateStep(DeltaTime,RodTip,BaitLocationCm,Pull,Flow):Pull;
   if(Line&&Line->bLineBroken){SetPhase(ESKFishingPhase::Escaped);OnSessionEscaped.Broadcast();break;}
   if(!FightStep(FishDistanceM,FishStamina01,Reel01,Tension,Line?Line->MaxTensionN:90.f,DeltaTime)){
     if(bReleaseNextCatch)
     {
      if(USKPhotoEncyclopediaAchievementComponent* Journal=GetOwner()?GetOwner()->FindComponentByClass<USKPhotoEncyclopediaAchievementComponent>():nullptr)
       Journal->Discover(PendingCatch.SpeciesId);
      OnSessionReleased.Broadcast(PendingCatch);
     }
     else if(USKInventoryComponent* Inv=Inventory()) Inv->AddCatch(PendingCatch);
     bReleaseNextCatch=false;SetPhase(ESKFishingPhase::Caught); OnSessionCaught.Broadcast(PendingCatch);}
   else if(GetOwner()){FVector Dir=BaitLocationCm-RodTip;Dir.Z=0;Dir.Normalize();
     BaitLocationCm=RodTip+Dir*FishDistanceM*100.f;} } break;
 default: break;}}

bool USKFishingSessionComponent::LoadSpeciesJson(const FString& Json)
{
 TSharedPtr<FJsonValue> Root;
 const TArray<TSharedPtr<FJsonValue>>* Items=nullptr;
 if(!FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Json),Root)||!Root.IsValid()||
    !Root->TryGetArray(Items)||!Items||Items->IsEmpty())return false;
 TMap<FName,FSKFishingSpeciesDefinition> Parsed;
 for(const TSharedPtr<FJsonValue>& Value:*Items)
 {
  const TSharedPtr<FJsonObject> Item=Value.IsValid()?Value->AsObject():nullptr;
  FString Id,Name,Category;double Min=0,Max=0,Price=0;
  if(!Item.IsValid()||!Item->TryGetStringField(TEXT("id"),Id)||Id.TrimStartAndEnd().IsEmpty()||
     !Item->TryGetStringField(TEXT("name"),Name)||Name.TrimStartAndEnd().IsEmpty()||
     !Item->TryGetStringField(TEXT("category"),Category)||
     !Item->TryGetNumberField(TEXT("minWeightKg"),Min)||!Item->TryGetNumberField(TEXT("maxWeightKg"),Max)||
     !Item->TryGetNumberField(TEXT("pricePerKg"),Price)||!FMath::IsFinite(Min)||!FMath::IsFinite(Max)||
     !FMath::IsFinite(Price)||Min<=0||Min>TNumericLimits<float>::Max()||
     Max<Min||Max>TNumericLimits<float>::Max()||Price<0||Price>MAX_int32||
     FMath::FloorToDouble(Price)!=Price)return false;
  FSKFishingSpeciesDefinition Definition;Definition.Id=FName(*Id);Definition.Name=FText::FromString(Name);
  Definition.MinWeightKg=static_cast<float>(Min);Definition.MaxWeightKg=static_cast<float>(Max);
  Definition.PricePerKg=static_cast<int32>(Price);
  if(Category==TEXT("ikan"))Definition.Category=ESKCatchCategory::Ikan;
  else if(Category==TEXT("udang"))Definition.Category=ESKCatchCategory::Udang;
  else if(Category==TEXT("kepiting"))Definition.Category=ESKCatchCategory::Kepiting;
  else return false;
  const TSharedPtr<FJsonValue>* Rare=Item->Values.Find(TEXT("rare"));
  if(Rare){if((*Rare)->Type!=EJson::Boolean)return false;Definition.bRare=(*Rare)->AsBool();}
  if(Definition.Id.IsNone()||Parsed.Contains(Definition.Id))return false;
  Parsed.Add(Definition.Id,Definition);
 }
 SpeciesData=MoveTemp(Parsed);return true;
}

bool USKFishingSessionComponent::LoadFishingSpotsJson(const FString& Json)
{
 TSharedPtr<FJsonObject> Root;
 const TArray<TSharedPtr<FJsonValue>>* Items=nullptr;
 if(!FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Json),Root)||!Root.IsValid()||
    !Root->TryGetArrayField(TEXT("spots"),Items)||!Items||Items->IsEmpty())return false;
 TArray<FSKFishingSpotDefinition> Parsed;
 TSet<FName> Ids;
 for(const TSharedPtr<FJsonValue>& Value:*Items)
 {
  const TSharedPtr<FJsonObject> Item=Value.IsValid()?Value->AsObject():nullptr;
  FString Id,Region;double Activity=0;
  const TArray<TSharedPtr<FJsonValue>>* Species=nullptr,*Hours=nullptr,*Rain=nullptr;
  if(!Item.IsValid()||!Item->TryGetStringField(TEXT("id"),Id)||Id.TrimStartAndEnd().IsEmpty()||
     !Item->TryGetStringField(TEXT("region"),Region)||Region.TrimStartAndEnd().IsEmpty()||
     !Item->TryGetNumberField(TEXT("activity"),Activity)||!FMath::IsFinite(Activity)||Activity<=0||Activity>2||
     !Item->TryGetArrayField(TEXT("species"),Species)||!Species||Species->IsEmpty()||
     !Item->TryGetArrayField(TEXT("hours"),Hours)||!Hours||Hours->Num()!=2||
     !Item->TryGetArrayField(TEXT("rain"),Rain)||!Rain||Rain->Num()!=2)return false;
  FSKFishingSpotDefinition Spot;Spot.Id=FName(*Id);Spot.Region=FName(*Region);Spot.Activity=static_cast<float>(Activity);
  if(Spot.Id.IsNone()||Spot.Region.IsNone()||Ids.Contains(Spot.Id))return false;
  Ids.Add(Spot.Id);
  for(const TSharedPtr<FJsonValue>& SpeciesValue:*Species)
  {
   if(!SpeciesValue.IsValid()||SpeciesValue->Type!=EJson::String)return false;
   const FName SpeciesId(*SpeciesValue->AsString());
   if(SpeciesId.IsNone()||Spot.Species.Contains(SpeciesId))return false;
   Spot.Species.Add(SpeciesId);
  }
  for(const TSharedPtr<FJsonValue>& Bound:*Hours)if(!Bound.IsValid()||Bound->Type!=EJson::Number)return false;
  for(const TSharedPtr<FJsonValue>& Bound:*Rain)if(!Bound.IsValid()||Bound->Type!=EJson::Number)return false;
  const double HourStart=(*Hours)[0]->AsNumber(),HourEnd=(*Hours)[1]->AsNumber();
  const double RainStart=(*Rain)[0]->AsNumber(),RainEnd=(*Rain)[1]->AsNumber();
  if(!FMath::IsFinite(HourStart)||!FMath::IsFinite(HourEnd)||HourStart<0||HourStart>HourEnd||HourEnd>24||
     !FMath::IsFinite(RainStart)||!FMath::IsFinite(RainEnd)||RainStart<0||RainStart>RainEnd||RainEnd>1)return false;
  Spot.Hours=FVector2D(HourStart,HourEnd);Spot.Rain=FVector2D(RainStart,RainEnd);
  Parsed.Add(Spot);
 }
 FishingSpots=MoveTemp(Parsed);return true;
}

FName USKFishingSessionComponent::PickSpotSpecies(const FSKFishingSpotDefinition& Spot,
 const FSKHabitatQuery& Query,int32 Seed,const USKHabitatSpawnSubsystem* Habitat) const
{
 if(!Habitat)return Spot.Species.IsEmpty()?NAME_None:Spot.Species[FRandomStream(Seed).RandRange(0,Spot.Species.Num()-1)];
 const TArray<float> Weights=Habitat->ComputeWeights(Query);
 TArray<FName> Candidates;TArray<float> CandidateWeights;float Total=0.f;
 for(int32 Index=0;Index<Habitat->Profiles.Num()&&Index<Weights.Num();++Index)
  if(Spot.Species.Contains(Habitat->Profiles[Index].SpeciesId)&&Weights[Index]>0.f)
  {Candidates.Add(Habitat->Profiles[Index].SpeciesId);CandidateWeights.Add(Weights[Index]);Total+=Weights[Index];}
 if(Candidates.IsEmpty())return Habitat->PickSpecies(Query,Seed);
 FRandomStream Random(Seed);float Roll=Random.FRand()*Total;
 for(int32 Index=0;Index<Candidates.Num();++Index)
 {Roll-=CandidateWeights[Index];if(Roll<=0.f)return Candidates[Index];}
 return Candidates.Last();
}

FSKCatchResult USKFishingSessionComponent::MakeConfiguredCatch(FName SpeciesId,int32 Seed) const
{
 const FSKFishingSpeciesDefinition* Definition=SpeciesData.Find(SpeciesId);
 if(!Definition)return MakeCatch(SpeciesId,Seed);
 FRandomStream Random(Seed);FSKCatchResult Catch;Catch.SpeciesId=Definition->Id;
 Catch.DisplayName=Definition->Name;Catch.Category=Definition->Category;Catch.bRare=Definition->bRare;
 Catch.WeightKg=FMath::Lerp(Definition->MinWeightKg,Definition->MaxWeightKg,FMath::Pow(Random.FRand(),1.6f));
 Catch.ValueRupiah=static_cast<int32>(FMath::Min<double>(MAX_int32,
  FMath::FloorToDouble(static_cast<double>(Catch.WeightKg)*Definition->PricePerKg/500.0+0.5)*500.0));
 return Catch;
}
