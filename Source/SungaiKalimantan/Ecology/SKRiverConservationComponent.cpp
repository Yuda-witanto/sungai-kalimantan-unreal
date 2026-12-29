#include "Ecology/SKRiverConservationComponent.h"

#include "Dom/JsonObject.h"
#include "Dom/JsonValue.h"
#include "Engine/GameInstance.h"
#include "Economy/SKReputationMarketEventComponent.h"
#include "SKCraftingComponent.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "System/SKPhotoEncyclopediaAchievementComponent.h"
#include "System/SKRuntimeDataSubsystem.h"

USKRiverConservationComponent::USKRiverConservationComponent()
{
 PrimaryComponentTick.bCanEverTick=false;
}

void USKRiverConservationComponent::BeginPlay()
{
 Super::BeginPlay();
 if(UGameInstance* GameInstance=GetWorld()?GetWorld()->GetGameInstance():nullptr)
  if(const USKRuntimeDataSubsystem* Data=GameInstance->GetSubsystem<USKRuntimeDataSubsystem>())
  {
   FString Json;
   if(Data->GetDocument(TEXT("conservation"),Json))LoadConservationJson(Json);
  }
}

bool USKRiverConservationComponent::LoadConservationJson(const FString& Json)
{
 TSharedPtr<FJsonObject> Root;
 const TArray<TSharedPtr<FJsonValue>>* RegionValues=nullptr;
 const TArray<TSharedPtr<FJsonValue>>* ActionValues=nullptr;
 const TSharedPtr<FJsonObject>* Effects=nullptr;
 double PriceBonus=0,ActivityMin=0,ActivityMax=0;
 if(!FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Json),Root)||!Root.IsValid()||
    !Root->TryGetArrayField(TEXT("regions"),RegionValues)||!RegionValues||RegionValues->IsEmpty()||
    !Root->TryGetArrayField(TEXT("actions"),ActionValues)||!ActionValues||ActionValues->IsEmpty()||
    !Root->TryGetObjectField(TEXT("quality_effects"),Effects)||!Effects||!Effects->IsValid()||
    !Effects->Get()->TryGetNumberField(TEXT("price_bonus_max"),PriceBonus)||
    !Effects->Get()->TryGetNumberField(TEXT("fish_activity_min"),ActivityMin)||
    !Effects->Get()->TryGetNumberField(TEXT("fish_activity_max"),ActivityMax)||
    !FMath::IsFinite(PriceBonus)||PriceBonus<0||PriceBonus>1||
    !FMath::IsFinite(ActivityMin)||!FMath::IsFinite(ActivityMax)||
    ActivityMin<0||ActivityMin>ActivityMax||ActivityMax>2)return false;
 TMap<FName,FSKConservationRegionState> NewRegions;
 for(const TSharedPtr<FJsonValue>& Value:*RegionValues)
 {
  const TSharedPtr<FJsonObject> Item=Value.IsValid()?Value->AsObject():nullptr;
  FString Id;double Quality=0,Trash=0;
  if(!Item.IsValid()||!Item->TryGetStringField(TEXT("id"),Id)||Id.TrimStartAndEnd().IsEmpty()||
     !Item->TryGetNumberField(TEXT("water_quality"),Quality)||!FMath::IsFinite(Quality)||Quality<0||Quality>100||
     !Item->TryGetNumberField(TEXT("trash"),Trash)||!FMath::IsFinite(Trash)||Trash<0||Trash>MAX_int32||
     FMath::FloorToDouble(Trash)!=Trash)return false;
  const FName RegionId(*Id);
  if(RegionId.IsNone()||NewRegions.Contains(RegionId))return false;
  FSKConservationRegionState State;State.WaterQuality=static_cast<float>(Quality);
  State.TrashRemaining=static_cast<int32>(Trash);NewRegions.Add(RegionId,State);
 }
 TMap<FName,FSKConservationActionDefinition> NewActions;
 for(const TSharedPtr<FJsonValue>& Value:*ActionValues)
 {
  const TSharedPtr<FJsonObject> Item=Value.IsValid()?Value->AsObject():nullptr;
  FString Id,ItemId;double Cost=0,QualityGain=0,Reputation=0;
  if(!Item.IsValid()||!Item->TryGetStringField(TEXT("id"),Id)||Id.TrimStartAndEnd().IsEmpty()||
     !Item->TryGetNumberField(TEXT("cost"),Cost)||!Item->TryGetNumberField(TEXT("quality_gain"),QualityGain)||
     !Item->TryGetNumberField(TEXT("reputation"),Reputation)||!FMath::IsFinite(Cost)||
     !FMath::IsFinite(QualityGain)||!FMath::IsFinite(Reputation)||Cost<0||Cost>MAX_int32||
     QualityGain<0||QualityGain>100||Reputation<0||Reputation>MAX_int32||
     FMath::FloorToDouble(Cost)!=Cost||FMath::FloorToDouble(Reputation)!=Reputation)return false;
  if(Cost>0&&(!Item->TryGetStringField(TEXT("item"),ItemId)||ItemId.TrimStartAndEnd().IsEmpty()))return false;
  FSKConservationActionDefinition Action;Action.Id=FName(*Id);
  Action.Item=ItemId.IsEmpty()?NAME_None:FName(*ItemId);Action.Cost=static_cast<int32>(Cost);
  Action.QualityGain=static_cast<float>(QualityGain);Action.Reputation=static_cast<int32>(Reputation);
  if(Action.Id.IsNone()||NewActions.Contains(Action.Id))return false;
  NewActions.Add(Action.Id,Action);
 }
 if(!NewActions.Contains(TEXT("angkat_sampah"))||!NewActions.Contains(TEXT("tanam_bakau"))||
    !NewActions.Contains(TEXT("tanam_pohon")))return false;
 Regions=MoveTemp(NewRegions);Actions=MoveTemp(NewActions);
 FishActivityMin=static_cast<float>(ActivityMin);FishActivityMax=static_cast<float>(ActivityMax);
 FishPriceBonusMax=static_cast<float>(PriceBonus);return true;
}

bool USKRiverConservationComponent::ApplyAction(FName Region,FName EventId,FName ActionId)
{
 FSKConservationRegionState* State=Regions.Find(Region);
 const FSKConservationActionDefinition* Action=Actions.Find(ActionId);
 if(!State||!Action||EventId.IsNone()||ActionEventIds.Contains(EventId)||
    (ActionId==TEXT("angkat_sampah")&&State->TrashRemaining<=0))return false;
 if(Action->Cost>0)
 {
  const USKCraftingComponent* Crafting=GetOwner()?GetOwner()->FindComponentByClass<USKCraftingComponent>():nullptr;
  if(!Crafting||Crafting->ItemCount(Action->Item)<Action->Cost)return false;
 }
 USKCraftingComponent* Crafting=GetOwner()?GetOwner()->FindComponentByClass<USKCraftingComponent>():nullptr;
 if(Action->Cost>0&&(!Crafting||!Crafting->ConsumeItem(Action->Item,Action->Cost)))return false;
 if(ActionId==TEXT("angkat_sampah")){--State->TrashRemaining;if(TrashCollected<MAX_int32)++TrashCollected;}
 else if(TreesPlanted<MAX_int32){++State->TreesPlanted;++TreesPlanted;}
 State->WaterQuality=FMath::Clamp(State->WaterQuality+Action->QualityGain,0.f,100.f);
 ActionEventIds.Add(EventId);
 if(USKReputationMarketEventComponent* Reputation=
   GetOwner()?GetOwner()->FindComponentByClass<USKReputationMarketEventComponent>():nullptr)
  Reputation->AddReputation(Region==TEXT("MuaraBakau")?TEXT("KampungBakauBaru"):TEXT("KampungLanting"),Action->Reputation);
 if(USKPhotoEncyclopediaAchievementComponent* Achievements=
   GetOwner()?GetOwner()->FindComponentByClass<USKPhotoEncyclopediaAchievementComponent>():nullptr)
  Achievements->RecordConservationAction(EventId);
 OnConservationAction.Broadcast(Region,ActionId);
 return true;
}

bool USKRiverConservationComponent::CollectTrash(FName Region,FName EventId)
{return ApplyAction(Region,EventId,TEXT("angkat_sampah"));}
bool USKRiverConservationComponent::PlantMangrove(FName Region,FName EventId)
{return ApplyAction(Region,EventId,TEXT("tanam_bakau"));}
bool USKRiverConservationComponent::PlantTree(FName Region,FName EventId)
{return ApplyAction(Region,EventId,TEXT("tanam_pohon"));}

float USKRiverConservationComponent::FishActivityMultiplier(FName Region) const
{
 const FSKConservationRegionState* State=Regions.Find(Region);
 return State?FMath::Lerp(FishActivityMin,FishActivityMax,State->WaterQuality/100.f):1.f;
}

float USKRiverConservationComponent::FishPriceMultiplier(FName Region) const
{
 const FSKConservationRegionState* State=Regions.Find(Region);
 return State?1.f+FishPriceBonusMax*State->WaterQuality/100.f:1.f;
}

float USKRiverConservationComponent::WaterQuality(FName Region) const
{
 const FSKConservationRegionState* State=Regions.Find(Region);
 return State?State->WaterQuality:50.f;
}

bool USKRiverConservationComponent::CanRestoreState(const TMap<FName,float>& Quality,
 const TMap<FName,int32>& Trash,const TMap<FName,int32>& Planted,const TSet<FName>& EventIds,
 int32 InTrashCollected,int32 InTreesPlanted) const
{
 if(InTrashCollected<0||InTreesPlanted<0||Quality.Num()!=Regions.Num()||
    Trash.Num()!=Regions.Num()||Planted.Num()!=Regions.Num())return false;
 for(const TPair<FName,float>& Entry:Quality)
  if(!Regions.Contains(Entry.Key)||!FMath::IsFinite(Entry.Value)||Entry.Value<0||Entry.Value>100)return false;
 for(const TPair<FName,int32>& Entry:Trash)
  if(!Regions.Contains(Entry.Key)||Entry.Value<0)return false;
 for(const TPair<FName,int32>& Entry:Planted)
  if(!Regions.Contains(Entry.Key)||Entry.Value<0)return false;
 for(FName Id:EventIds)if(Id.IsNone())return false;
 return true;
}

bool USKRiverConservationComponent::RestoreState(const TMap<FName,float>& Quality,
 const TMap<FName,int32>& Trash,const TMap<FName,int32>& Planted,const TSet<FName>& EventIds,
 int32 InTrashCollected,int32 InTreesPlanted)
{
 if(!CanRestoreState(Quality,Trash,Planted,EventIds,InTrashCollected,InTreesPlanted))return false;
 for(TPair<FName,FSKConservationRegionState>& Entry:Regions)
 {
  Entry.Value.WaterQuality=Quality.FindRef(Entry.Key);
  Entry.Value.TrashRemaining=Trash.FindRef(Entry.Key);
  Entry.Value.TreesPlanted=Planted.FindRef(Entry.Key);
 }
 ActionEventIds=EventIds;TrashCollected=InTrashCollected;TreesPlanted=InTreesPlanted;return true;
}

void USKRiverConservationComponent::ExportState(TMap<FName,float>& Quality,TMap<FName,int32>& Trash,
 TMap<FName,int32>& Planted,TSet<FName>& EventIds,int32& OutTrashCollected,int32& OutTreesPlanted) const
{
 Quality.Reset();Trash.Reset();Planted.Reset();
 for(const TPair<FName,FSKConservationRegionState>& Entry:Regions)
 {
  Quality.Add(Entry.Key,Entry.Value.WaterQuality);
  Trash.Add(Entry.Key,Entry.Value.TrashRemaining);
  Planted.Add(Entry.Key,Entry.Value.TreesPlanted);
 }
 EventIds=ActionEventIds;OutTrashCollected=TrashCollected;OutTreesPlanted=TreesPlanted;
}
