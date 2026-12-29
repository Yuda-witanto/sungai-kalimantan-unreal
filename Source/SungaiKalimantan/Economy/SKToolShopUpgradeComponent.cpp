#include "SKToolShopUpgradeComponent.h"
#include "Dom/JsonObject.h"
#include "Dom/JsonValue.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
USKToolShopUpgradeComponent::USKToolShopUpgradeComponent(){PrimaryComponentTick.bCanEverTick=false;}

namespace
{
bool IsKnownUpgrade(FName Item)
{
 static const FName Items[]={FName(TEXT("PancingBambu")),FName(TEXT("PancingKarbon")),FName(TEXT("JalaNilon")),
  FName(TEXT("BubuRotan")),FName(TEXT("BubuKawat")),FName(TEXT("PerangkapKepiting")),FName(TEXT("MesinKlotok")),
  FName(TEXT("LampuKepala")),FName(TEXT("KotakEs"))};
 for(const FName Known:Items)if(Known==Item)return true;
 return false;
}
}
int32 USKToolShopUpgradeComponent::Price(FName I) const {
 const int32 L=Levels.FindRef(I);
 if(const FSKBoatUpgradeDefinition* Definition=UpgradeDefinitions.Find(I))
  return L<0||L>=MaxLevel?0:static_cast<int32>(FMath::Min<int64>(MAX_int32,
   static_cast<int64>(Definition->BaseCost)*(L+1)*(L+1)));
 if(!IsKnownUpgrade(I)||L<0||L>=5)return 0;
 return static_cast<int32>(75000LL*(L+1)*(L+1));
}
bool USKToolShopUpgradeComponent::CanUpgrade(FName I,int32 R) const
{
 if(R<0||Price(I)<=0||R<Price(I))return false;
 if(const FSKBoatUpgradeDefinition* Definition=UpgradeDefinitions.Find(I))
  return Definition->Prerequisite.IsNone()||Levels.FindRef(Definition->Prerequisite)>=1;
 return true;
}
bool USKToolShopUpgradeComponent::Upgrade(FName I,int32& R){
 const int32 P=Price(I);
 if(P<=0||!CanUpgrade(I,R))return false;
 R-=P;Levels.FindOrAdd(I)++;return true;
}

bool USKToolShopUpgradeComponent::LoadUpgradeDataJson(const FString& Json)
{
 TSharedPtr<FJsonObject> Root;
 const TArray<TSharedPtr<FJsonValue>>* Items=nullptr;
 double Max=0;
 if(!FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Json),Root)||!Root.IsValid()||
    !Root->TryGetArrayField(TEXT("upgrades"),Items)||!Items||Items->IsEmpty()||
    !Root->TryGetNumberField(TEXT("max_level"),Max)||!FMath::IsFinite(Max)||Max<1||Max>100||
    FMath::FloorToDouble(Max)!=Max)return false;
 TMap<FName,FSKBoatUpgradeDefinition> NewDefinitions;
 for(const TSharedPtr<FJsonValue>& Value:*Items)
 {
  const TSharedPtr<FJsonObject> Item=Value.IsValid()?Value->AsObject():nullptr;
  FString Id,Prerequisite;
  double Cost=0,Speed=0,Resistance=0,Capacity=0,Durability=0,Fuel=0,Light=0,Net=0;
  if(!Item.IsValid()||!Item->TryGetStringField(TEXT("id"),Id)||Id.TrimStartAndEnd().IsEmpty()||
     !Item->TryGetNumberField(TEXT("base_cost"),Cost)||!FMath::IsFinite(Cost)||Cost<1||Cost>MAX_int32||
     FMath::FloorToDouble(Cost)!=Cost||!Item->TryGetNumberField(TEXT("speed"),Speed)||
     !Item->TryGetNumberField(TEXT("current_resistance"),Resistance)||!Item->TryGetNumberField(TEXT("capacity_kg"),Capacity)||
     !Item->TryGetNumberField(TEXT("durability"),Durability)||!Item->TryGetNumberField(TEXT("fuel_efficiency"),Fuel)||
     !Item->TryGetNumberField(TEXT("light"),Light)||!Item->TryGetNumberField(TEXT("net_capacity"),Net)||
     !FMath::IsFinite(Speed)||!FMath::IsFinite(Resistance)||!FMath::IsFinite(Capacity)||
     !FMath::IsFinite(Durability)||!FMath::IsFinite(Fuel)||!FMath::IsFinite(Light)||!FMath::IsFinite(Net)||
     Speed<0||Resistance<0||Capacity<0||Durability<0||Fuel<0||Light<0||Net<0||
     Speed>MAX_int32||Resistance>MAX_int32||Capacity>MAX_int32||Durability>MAX_int32||
     Fuel>MAX_int32||Light>MAX_int32||Net>MAX_int32||FMath::FloorToDouble(Net)!=Net)
   return false;
  const TSharedPtr<FJsonValue>* PrerequisiteValue=Item->Values.Find(TEXT("prerequisite"));
  if(!PrerequisiteValue)return false;
  if((*PrerequisiteValue)->Type==EJson::String)Prerequisite=(*PrerequisiteValue)->AsString();
  else if((*PrerequisiteValue)->Type!=EJson::Null)return false;
  FSKBoatUpgradeDefinition Definition;
  Definition.Id=FName(*Id);Definition.Prerequisite=Prerequisite.IsEmpty()?NAME_None:FName(*Prerequisite);
  Definition.BaseCost=static_cast<int32>(Cost);
  Definition.PerLevel.Speed=static_cast<float>(Speed);
  Definition.PerLevel.CurrentResistance=static_cast<float>(Resistance);
  Definition.PerLevel.CapacityKg=static_cast<float>(Capacity);
  Definition.PerLevel.Durability=static_cast<float>(Durability);
  Definition.PerLevel.FuelEfficiency=static_cast<float>(Fuel);
  Definition.PerLevel.Light=static_cast<float>(Light);
  Definition.PerLevel.NetCapacity=static_cast<int32>(Net);
  if(Definition.Id.IsNone()||NewDefinitions.Contains(Definition.Id))return false;
  NewDefinitions.Add(Definition.Id,MoveTemp(Definition));
 }
 for(const TPair<FName,FSKBoatUpgradeDefinition>& Entry:NewDefinitions)
  if(!Entry.Value.Prerequisite.IsNone()&&!NewDefinitions.Contains(Entry.Value.Prerequisite))return false;
 UpgradeDefinitions=MoveTemp(NewDefinitions);MaxLevel=static_cast<int32>(Max);return true;
}

FSKBoatUpgradeEffects USKToolShopUpgradeComponent::BoatEffects() const
{
 FSKBoatUpgradeEffects Total;
 for(const TPair<FName,FSKBoatUpgradeDefinition>& Entry:UpgradeDefinitions)
 {
  const int32 Level=FMath::Clamp(Levels.FindRef(Entry.Key),0,MaxLevel);
  Total.Speed+=Entry.Value.PerLevel.Speed*Level;
  Total.CurrentResistance+=Entry.Value.PerLevel.CurrentResistance*Level;
  Total.CapacityKg+=Entry.Value.PerLevel.CapacityKg*Level;
  Total.Durability+=Entry.Value.PerLevel.Durability*Level;
  Total.FuelEfficiency+=Entry.Value.PerLevel.FuelEfficiency*Level;
  Total.Light+=Entry.Value.PerLevel.Light*Level;
  Total.NetCapacity=static_cast<int32>(FMath::Min<int64>(MAX_int32,
   static_cast<int64>(Total.NetCapacity)+static_cast<int64>(Entry.Value.PerLevel.NetCapacity)*Level));
 }
 Total.Speed=FMath::Clamp(Total.Speed,0.f,1.f);
 Total.CurrentResistance=FMath::Clamp(Total.CurrentResistance,0.f,1.f);
 Total.FuelEfficiency=FMath::Clamp(Total.FuelEfficiency,0.f,0.8f);
 Total.Durability=FMath::Clamp(Total.Durability,0.f,1.f);
 return Total;
}

