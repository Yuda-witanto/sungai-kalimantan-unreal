#include "SKMarketComponent.h"
#include "SKInventoryComponent.h"
#include "Dom/JsonObject.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "System/SKRuntimeDataSubsystem.h"
#include "World/SKSeasonWeatherComponent.h"
#include "SKDayWeatherManager.h"
#include "Hydro/SKRiverFlowFieldSubsystem.h"
#include "World/SKWorldExpansionComponent.h"
#include "Ecology/SKRiverConservationComponent.h"
#include "SKCraftingComponent.h"
#include "Engine/GameInstance.h"
#include "EngineUtils.h"

USKMarketComponent::USKMarketComponent()
{
 FSKMarketItem Bait;Bait.Id=TEXT("umpan_cacing");Bait.UnitPriceRupiah=2500;Bait.Stock=40;Bait.MaxStock=100;
 Catalog.Add(Bait.Id,Bait);
 FSKMarketItem Shrimp;Shrimp.Id=TEXT("umpan_udang_kecil");Shrimp.UnitPriceRupiah=5000;Shrimp.Stock=25;Shrimp.MaxStock=80;
 Catalog.Add(Shrimp.Id,Shrimp);
 FSKMarketItem Trap;Trap.Id=TEXT("bubu_rotan");Trap.UnitPriceRupiah=45000;Trap.Stock=8;Trap.MaxStock=20;
 Catalog.Add(Trap.Id,Trap);
 InitialStock=GetStockState();
}

void USKMarketComponent::BeginPlay()
{
 Super::BeginPlay();
 if (UGameInstance* GI=GetWorld()?GetWorld()->GetGameInstance():nullptr)
  if (USKRuntimeDataSubsystem* Data=GI->GetSubsystem<USKRuntimeDataSubsystem>())
  {
   FString Json;
   if(Data->GetDocument(TEXT("items"),Json)) LoadCatalogJson(Json);
  }
}

bool USKMarketComponent::LoadCatalogJson(const FString& Json)
{
 TSharedPtr<FJsonObject> Root;
 if(!FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Json),Root)||!Root.IsValid())return false;
 const TArray<TSharedPtr<FJsonValue>>* Items=nullptr;
 if(!Root->TryGetArrayField(TEXT("items"),Items)||!Items||Items->Num()==0)return false;
 TMap<FName,FSKMarketItem> Parsed;
 for(const TSharedPtr<FJsonValue>& Value:*Items)
 {
  const TSharedPtr<FJsonObject> Item=Value.IsValid()?Value->AsObject():nullptr;
  if(!Item.IsValid())return false;
  FString Id; double Price=0,Stock=0,MaxStock=0;
  if(!Item->TryGetStringField(TEXT("id"),Id)||Id.TrimStartAndEnd().IsEmpty()||
     !Item->TryGetNumberField(TEXT("price_rupiah"),Price)||
     !Item->TryGetNumberField(TEXT("stock"),Stock)||
     !Item->TryGetNumberField(TEXT("max_stock"),MaxStock)||
     !FMath::IsFinite(Price)||!FMath::IsFinite(Stock)||!FMath::IsFinite(MaxStock)||
     Price<0||Price>MAX_int32||FMath::FloorToDouble(Price)!=Price||
     Stock<0||Stock>MAX_int32||FMath::FloorToDouble(Stock)!=Stock||
     MaxStock<Stock||MaxStock>MAX_int32||FMath::FloorToDouble(MaxStock)!=MaxStock)return false;
  FSKMarketItem Good;Good.Id=FName(*Id);Good.UnitPriceRupiah=static_cast<int32>(Price);
  Good.Stock=static_cast<int32>(Stock);Good.MaxStock=static_cast<int32>(MaxStock);
  if(Good.Id.IsNone()||Parsed.Contains(Good.Id))return false;
  Parsed.Add(Good.Id,Good);
 }
 Catalog=MoveTemp(Parsed);
 InitialStock=GetStockState();
 return true;
}

TMap<FName,int32> USKMarketComponent::GetStockState() const
{
 TMap<FName,int32> State;
 for(const TPair<FName,FSKMarketItem>& Pair:Catalog)State.Add(Pair.Key,Pair.Value.Stock);
 return State;
}

bool USKMarketComponent::CanRestoreStockState(const TMap<FName,int32>& State) const
{
 if(State.Num()!=Catalog.Num())return false;
 for(const TPair<FName,FSKMarketItem>& Pair:Catalog)
 {
  const int32* Stock=State.Find(Pair.Key);
  if(!Stock||*Stock<0||*Stock>Pair.Value.MaxStock)return false;
 }
 return true;
}

void USKMarketComponent::RestoreStockState(const TMap<FName,int32>& State)
{
 if(!CanRestoreStockState(State))return;
 for(const TPair<FName,int32>& Pair:State)Catalog.FindChecked(Pair.Key).Stock=Pair.Value;
}

void USKMarketComponent::ResetStockState()
{
 if(CanRestoreStockState(InitialStock))RestoreStockState(InitialStock);
}

float USKMarketComponent::ComputeEnvironmentalMultiplier(float Rain01,float FlowSpeedCmPerSec)
{
 if(!FMath::IsFinite(Rain01)||!FMath::IsFinite(FlowSpeedCmPerSec))return 1.f;
 const float Rain=FMath::Clamp(Rain01,0.f,1.f);
 const float Flow=FMath::Clamp(FlowSpeedCmPerSec,0.f,300.f)/300.f;
 return FMath::Clamp(1.f+0.12f*Rain-0.08f*Flow,0.8f,1.2f);
}

void USKMarketComponent::SetEnvironmentalConditions(float Rain01,float FlowSpeedCmPerSec)
{
 EnvironmentalMultiplier=ComputeEnvironmentalMultiplier(Rain01,FlowSpeedCmPerSec);
}

void USKMarketComponent::RefreshEnvironmentalConditions()
{
 float Rain=0.f,FlowSpeed=0.f;
 if(const AActor* Owner=GetOwner())
 {
  if(const USKSeasonWeatherComponent* Weather=Owner->FindComponentByClass<USKSeasonWeatherComponent>())Rain=Weather->Rain01;
  for(TActorIterator<ASKDayWeatherManager> It(Owner->GetWorld());It;++It)
  {
   Rain=It->Weather==ESKWeather::Hujan?0.7f:(It->Weather==ESKWeather::HujanLebat?1.f:0.f);
   break;
  }
  if(const UWorld* World=Owner->GetWorld())
   if(const USKRiverFlowFieldSubsystem* Flow=World->GetSubsystem<USKRiverFlowFieldSubsystem>())
    FlowSpeed=Flow->SampleRiver(Owner->GetActorLocation()).FlowVelocityCmPerSec.Size();
  if(const USKWorldExpansionComponent* Expansion=Owner->FindComponentByClass<USKWorldExpansionComponent>())
   if(const USKRiverConservationComponent* Conservation=Owner->FindComponentByClass<USKRiverConservationComponent>())
    ConservationMultiplier=Conservation->FishPriceMultiplier(Expansion->BranchAt(Owner->GetActorLocation()));
 }
 SetEnvironmentalConditions(Rain,FlowSpeed);
}

int32 USKMarketComponent::QuoteItem(FName ItemId) const
{
 const FSKMarketItem* Item=Catalog.Find(ItemId);
 if(!Item||Item->UnitPriceRupiah<0||!IsMarketStateValid())return 0;
 const double Quote=static_cast<double>(Item->UnitPriceRupiah)*FMath::Clamp(BaseMultiplier,0.7f,1.4f)*
  FMath::Clamp(EnvironmentalMultiplier,0.8f,1.2f)*FMath::Clamp(ConservationMultiplier,1.f,1.15f);
 return static_cast<int32>(FMath::Min<double>(FMath::FloorToDouble(Quote+0.5),MAX_int32));
}

bool USKMarketComponent::IsMarketStateValid() const
{
 if(!FMath::IsFinite(BaseMultiplier)||BaseMultiplier<0.7f||BaseMultiplier>1.4f||
    !FMath::IsFinite(EnvironmentalMultiplier)||EnvironmentalMultiplier<0.8f||EnvironmentalMultiplier>1.2f||
    !FMath::IsFinite(ConservationMultiplier)||ConservationMultiplier<1.f||ConservationMultiplier>1.15f)return false;
 for(const TPair<FName,float>& Demand:DemandBySpecies)
  if(Demand.Key.IsNone()||!FMath::IsFinite(Demand.Value)||Demand.Value<0.f)return false;
 return true;
}

bool USKMarketComponent::BuyItem(FName ItemId,int32 Quantity,USKInventoryComponent* Inventory)
{
 RefreshEnvironmentalConditions();
 FSKMarketItem* Item=Catalog.Find(ItemId);
 if(!Item||!Inventory||Quantity<=0||Inventory->MoneyRupiah<0||Item->UnitPriceRupiah<0||
    !IsMarketStateValid()||Item->Stock<Quantity)return false;
 const int32 Unit=QuoteItem(ItemId);
 const int64 Total=static_cast<int64>(Unit)*Quantity;
 const int64 Owned=Inventory->Goods.FindRef(ItemId);
 if(Total>Inventory->MoneyRupiah||Owned<0||Owned+Quantity>MAX_int32)return false;
 const int64 MaterialValue=StaticEnum<ESKMaterial>()->GetValueByNameString(ItemId.ToString());
 USKCraftingComponent* Crafting=GetOwner()?GetOwner()->FindComponentByClass<USKCraftingComponent>():nullptr;
 if(MaterialValue!=INDEX_NONE&&Crafting&&
    static_cast<int64>(Crafting->Materials.FindRef(static_cast<ESKMaterial>(MaterialValue)))+Quantity>MAX_int32)return false;
 Inventory->MoneyRupiah-=static_cast<int32>(Total);
 if(MaterialValue!=INDEX_NONE&&Crafting)Crafting->AddMaterial(static_cast<ESKMaterial>(MaterialValue),Quantity);
 else Inventory->Goods.Add(ItemId,static_cast<int32>(Owned+Quantity));
 Item->Stock-=Quantity;
 return true;
}

bool USKMarketComponent::SellItem(FName ItemId,int32 Quantity,USKInventoryComponent* Inventory)
{
 RefreshEnvironmentalConditions();
 FSKMarketItem* Item=Catalog.Find(ItemId);
 if(!Item||!Inventory||Quantity<=0||Inventory->MoneyRupiah<0||Item->UnitPriceRupiah<0||
    !IsMarketStateValid()||
    Inventory->Goods.FindRef(ItemId)<Quantity||Item->MaxStock<Item->Stock||
    Quantity>Item->MaxStock-Item->Stock)return false;
 const int64 Total=static_cast<int64>(QuoteItem(ItemId))*Quantity;
 if(Total>MAX_int32-Inventory->MoneyRupiah)return false;
 const int32 Left=Inventory->Goods.FindRef(ItemId)-Quantity;
 if(Left==0)Inventory->Goods.Remove(ItemId);else Inventory->Goods.Add(ItemId,Left);
 Inventory->MoneyRupiah+=static_cast<int32>(Total);
 Item->Stock+=Quantity;
 return true;
}

int32 USKMarketComponent::QuoteCatch(const FSKCatchResult& C) const{
 if(C.SpeciesId.IsNone()||C.ValueRupiah<0||!IsMarketStateValid())return 0;
 const float* Demand=DemandBySpecies.Find(C.SpeciesId);
 const float Multiplier=Demand?*Demand:1.f;
 if(!FMath::IsFinite(Multiplier)||Multiplier<0.f)return 0;
 const double Quote=static_cast<double>(C.ValueRupiah)*BaseMultiplier*EnvironmentalMultiplier*
  ConservationMultiplier*Multiplier;
 const double Rounded=FMath::Min<double>(Quote+0.5,static_cast<double>(MAX_int32));
 return static_cast<int32>(static_cast<int64>(Rounded));
}
void USKMarketComponent::AdvanceMarket(float R){
 if(!FMath::IsFinite(R))return;
 BaseMultiplier=FMath::Clamp(0.85f+FMath::Clamp(R,0.f,1.f)*0.4f,0.7f,1.4f);
}
