#include "SKPhotoEncyclopediaAchievementComponent.h"
#include "Engine/GameInstance.h"
#include "Dom/JsonObject.h"
#include "Dom/JsonValue.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "System/SKRuntimeDataSubsystem.h"
USKPhotoEncyclopediaAchievementComponent::USKPhotoEncyclopediaAchievementComponent(){PrimaryComponentTick.bCanEverTick=false;}

void USKPhotoEncyclopediaAchievementComponent::BeginPlay()
{
 Super::BeginPlay();
 if(UGameInstance* GI=GetWorld()?GetWorld()->GetGameInstance():nullptr)
  if(USKRuntimeDataSubsystem* Data=GI->GetSubsystem<USKRuntimeDataSubsystem>())
  {
   FString Json;
   if(Data->GetDocument(TEXT("achievements"),Json))LoadAchievementsJson(Json);
  }
}

bool USKPhotoEncyclopediaAchievementComponent::LoadAchievementsJson(const FString& Json)
{
 TSharedPtr<FJsonObject> Root;
 const TArray<TSharedPtr<FJsonValue>>* Items=nullptr;
 if(!FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Json),Root)||!Root.IsValid()||
    !Root->TryGetArrayField(TEXT("achievements"),Items)||!Items||Items->Num()==0)return false;
 TMap<FName,int32> NewRewards,NewThresholds;
 for(const TSharedPtr<FJsonValue>& Value:*Items)
 {
  const TSharedPtr<FJsonObject> Item=Value.IsValid()?Value->AsObject():nullptr;
  FString Id,Category;double Threshold=0,Reward=0;
  if(!Item.IsValid()||!Item->TryGetStringField(TEXT("id"),Id)||Id.TrimStartAndEnd().IsEmpty()||
    !Item->TryGetStringField(TEXT("category"),Category)||!Item->TryGetNumberField(TEXT("threshold"),Threshold)||
    !Item->TryGetNumberField(TEXT("reward_rupiah"),Reward)||!FMath::IsFinite(Threshold)||
    !FMath::IsFinite(Reward)||Threshold<1||Threshold>MAX_int32||Reward<0||Reward>MAX_int32||
    FMath::FloorToDouble(Threshold)!=Threshold||FMath::FloorToDouble(Reward)!=Reward)return false;
  if(Category!=TEXT("exploration")&&Category!=TEXT("quest")&&Category!=TEXT("market")&&
     Category!=TEXT("conservation")&&Category!=TEXT("fishing"))return false;
  const FName Key(*Id);
  if(Key.IsNone()||NewRewards.Contains(Key))return false;
  NewRewards.Add(Key,static_cast<int32>(Reward));NewThresholds.Add(Key,static_cast<int32>(Threshold));
 }
 Rewards=MoveTemp(NewRewards);Thresholds=MoveTemp(NewThresholds);return true;
}

void USKPhotoEncyclopediaAchievementComponent::UnlockAtThreshold(FName Id,int32 Count,int32 DefaultThreshold)
{
 const int32* Threshold=Thresholds.Find(Id);
 if(Count>=(Threshold?*Threshold:DefaultThreshold))Unlock(Id);
}

bool USKPhotoEncyclopediaAchievementComponent::Discover(FName S)
{
 if(S.IsNone())return false;
 const bool bNew=!Discovered.Contains(S);Discovered.Add(S);
 return bNew;
}
bool USKPhotoEncyclopediaAchievementComponent::RecordExploration(FName Region)
{
 if(Region.IsNone())return false;
 const bool bNew=!VisitedRegions.Contains(Region);VisitedRegions.Add(Region);
 UnlockAtThreshold(TEXT("PenjelajahSungai"),VisitedRegions.Num(),4);return bNew;
}
bool USKPhotoEncyclopediaAchievementComponent::RecordSpeciesCatch(FName Species)
{
 if(Species.IsNone())return false;
 const int32 Count=SpeciesCatchCounts.FindRef(Species);
 if(Count<MAX_int32)SpeciesCatchCounts.Add(Species,Count+1);
 Discover(Species);
 if(Species==TEXT("baung"))UnlockAtThreshold(TEXT("PawangBaung"),SpeciesCatchCounts.FindRef(Species),25);
 return true;
}
bool USKPhotoEncyclopediaAchievementComponent::RecordBubuCatch(int32 Count)
{
 if(Count<=0||BubuCatches>MAX_int32-Count)return false;
 BubuCatches+=Count;UnlockAtThreshold(TEXT("RajaBubu"),BubuCatches,10);return true;
}
void USKPhotoEncyclopediaAchievementComponent::TakePhoto(){if(Photos<MAX_int32)++Photos;UnlockAtThreshold(TEXT("FotograferHutan"),Photos,20);}
bool USKPhotoEncyclopediaAchievementComponent::Unlock(FName Id){ if(Id.IsNone())return false;bool New=!Achievements.Contains(Id); Achievements.Add(Id); return New; }
bool USKPhotoEncyclopediaAchievementComponent::RecordQuestCompleted(){if(QuestsCompleted<MAX_int32)++QuestsCompleted;UnlockAtThreshold(TEXT("NelayanLegendaris"),QuestsCompleted,3);return true;}
bool USKPhotoEncyclopediaAchievementComponent::RecordMarketSale(){if(MarketSales<MAX_int32)++MarketSales;UnlockAtThreshold(TEXT("RajaPasar"),MarketSales,10);return true;}
bool USKPhotoEncyclopediaAchievementComponent::RecordConservationAction(FName ActionId)
{
 if(ActionId.IsNone()||ConservationEventIds.Contains(ActionId))return false;
 ConservationEventIds.Add(ActionId);if(ConservationActions<MAX_int32)++ConservationActions;
 UnlockAtThreshold(TEXT("SahabatBakau"),ConservationActions,5);return true;
}
bool USKPhotoEncyclopediaAchievementComponent::ClaimReward(FName Id,int32& MoneyRupiah)
{
 const int32 Reward=Rewards.FindRef(Id);
 if(!Achievements.Contains(Id)||!Rewards.Contains(Id)||ClaimedRewards.Contains(Id)||
    Reward<0||MoneyRupiah<0||Reward>MAX_int32-MoneyRupiah)return false;
 MoneyRupiah+=Reward;ClaimedRewards.Add(Id);return true;
}

