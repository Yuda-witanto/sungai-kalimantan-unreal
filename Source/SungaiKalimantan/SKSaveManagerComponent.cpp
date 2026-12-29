#include "SKSaveManagerComponent.h"
#include "SKSaveGame.h"
#include "SKInventoryComponent.h"
#include "SKFishingComponent.h"
#include "SKBubuComponent.h"
#include "Narrative/SKDialogueQuestComponent.h"
#include "System/SKSaveIntegrityComponent.h"
#include "SKMarketComponent.h"
#include "Economy/SKReputationMarketEventComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/Crc.h"
#include "Math/UnrealMathUtility.h"

namespace
{
bool IsFiniteVector(const FVector& Value)
{
 return FMath::IsFinite(Value.X)&&FMath::IsFinite(Value.Y)&&FMath::IsFinite(Value.Z);
}

bool IsValidCatch(const FSKCatchResult& Catch)
{
 return !Catch.SpeciesId.IsNone()&&FMath::IsFinite(Catch.WeightKg)&&
  Catch.WeightKg>0.f&&Catch.ValueRupiah>=0&&
  static_cast<uint8>(Catch.Category)<=static_cast<uint8>(ESKCatchCategory::Kepiting);
}

uint32 SaveDataChecksum(const USKSaveGame& Save)
{
 FString Data=FString::Printf(TEXT("%d|%.9g|%.9g|%.9g|%d"),
  Save.SaveVersion,Save.PlayerLocationCm.X,Save.PlayerLocationCm.Y,Save.PlayerLocationCm.Z,
  static_cast<uint8>(Save.CurrentTool));
 Data+=FString::Printf(TEXT("|%.9g|%d"),Save.DayMinutes,Save.MoneyRupiah);
 for(const FSKCatchResult& Catch:Save.Catches)
  Data+=FString::Printf(TEXT("|C:%s:%.9g:%d:%d:%d"),*Catch.SpeciesId.ToString(),
   Catch.WeightKg,Catch.ValueRupiah,static_cast<uint8>(Catch.Category),Catch.bRare?1:0);
 for(const FVector& Location:Save.BubuLocationsCm)
  Data+=FString::Printf(TEXT("|B:%.9g:%.9g:%.9g"),Location.X,Location.Y,Location.Z);
 for(const FSKPlacedBubu& Bubu:Save.PlacedBubu)
  Data+=FString::Printf(TEXT("|P:%.9g:%.9g:%.9g:%.9g:%.9g:%.9g"),
   Bubu.LocationCm.X,Bubu.LocationCm.Y,Bubu.LocationCm.Z,Bubu.SoakSeconds,
   Bubu.DepthCm,Bubu.DistanceToBankCm);
 for(const FSKDialogueQuestSaveState& Quest:Save.QuestStates)
  Data+=FString::Printf(TEXT("|Q:%s:%d:%d"),*Quest.Id.ToString(),
   static_cast<uint8>(Quest.State),Quest.Progress);
 if(Save.SaveVersion>=9)
 {
  TArray<FName> Keys;Save.Goods.GetKeys(Keys);
  Keys.Sort([](const FName& A,const FName& B){return A.ToString()<B.ToString();});
  for(const FName Key:Keys)Data+=FString::Printf(TEXT("|G:%s:%d"),*Key.ToString(),Save.Goods.FindRef(Key));
  Keys.Reset();Save.MarketStock.GetKeys(Keys);
  Keys.Sort([](const FName& A,const FName& B){return A.ToString()<B.ToString();});
  for(const FName Key:Keys)Data+=FString::Printf(TEXT("|M:%s:%d"),*Key.ToString(),Save.MarketStock.FindRef(Key));
  Keys.Reset();Save.Reputation.GetKeys(Keys);
  Keys.Sort([](const FName& A,const FName& B){return A.ToString()<B.ToString();});
  for(const FName Key:Keys)Data+=FString::Printf(TEXT("|R:%s:%d"),*Key.ToString(),Save.Reputation.FindRef(Key));
  for(const FSKDialogueQuestSaveState& Quest:Save.QuestStates)
   Data+=FString::Printf(TEXT("|QO:%s:%d"),*Quest.Id.ToString(),Quest.ObjectiveIndex);
 }
 return FCrc::StrCrc32(*Data);
}
}

bool USKSaveManagerComponent::SaveNow(float DayMinutes){
 AActor* Owner=GetOwner(); if(!Owner)return false;
 if(!FMath::IsFinite(DayMinutes)||DayMinutes<0.f||DayMinutes>=1440.f||!IsFiniteVector(Owner->GetActorLocation()))return false;
 USKSaveGame* Save=Cast<USKSaveGame>(UGameplayStatics::CreateSaveGameObject(USKSaveGame::StaticClass()));
 if(!Save)return false;
 USKDialogueQuestComponent* Quest=Owner->FindComponentByClass<USKDialogueQuestComponent>();
 USKInventoryComponent* Inv=Owner->FindComponentByClass<USKInventoryComponent>();
 USKFishingComponent* Fish=Owner->FindComponentByClass<USKFishingComponent>();
 USKBubuComponent* Bubu=Owner->FindComponentByClass<USKBubuComponent>();
 USKMarketComponent* Market=Owner->FindComponentByClass<USKMarketComponent>();
 USKReputationMarketEventComponent* Reputation=Owner->FindComponentByClass<USKReputationMarketEventComponent>();
 USKSaveIntegrityComponent* Integrity=Owner->FindComponentByClass<USKSaveIntegrityComponent>();
 if(!Quest||!Inv||!Fish||!Bubu||!Integrity||
    static_cast<uint8>(Fish->CurrentTool)>static_cast<uint8>(ESKTool::Bubu)||Inv->MoneyRupiah<0)return false;
 for(const FSKCatchResult& Catch:Inv->Catches)if(!IsValidCatch(Catch))return false;
 for(const TPair<FName,int32>& Good:Inv->Goods)if(Good.Key.IsNone()||Good.Value<0)return false;
 Save->MoneyRupiah=Inv->MoneyRupiah;Save->Catches=Inv->Catches;Save->CurrentTool=Fish->CurrentTool;
 if(!Bubu->CanRestorePlaced(Bubu->Placed))return false;
 Save->PlacedBubu=Bubu->Placed;
 Save->PlayerLocationCm=Owner->GetActorLocation(); Save->DayMinutes=DayMinutes; Save->SaveVersion=9;
 Save->Goods=Inv->Goods;
 if(Reputation)Save->Reputation=Reputation->Reputation;
 if(Market)Save->MarketStock=Market->GetStockState();
 for(const TPair<FName,int32>& Entry:Save->Reputation)if(Entry.Key.IsNone()||Entry.Value<-100||Entry.Value>100)return false;
 Save->QuestStates=Quest->GetSaveState();
 if(!Quest->CanRestoreSaveState(Save->QuestStates))return false;
 Save->IntegrityChecksum=Integrity->Checksum(Save->MoneyRupiah,Save->Catches.Num(),Save->SaveVersion)^
  static_cast<int64>(SaveDataChecksum(*Save));
 return UGameplayStatics::SaveGameToSlot(Save,SlotName,0);}
bool USKSaveManagerComponent::LoadNow(float& OutDayMinutes){
 AActor* Owner=GetOwner(); if(!Owner||!UGameplayStatics::DoesSaveGameExist(SlotName,0))return false;
 USKSaveGame* Save=Cast<USKSaveGame>(UGameplayStatics::LoadGameFromSlot(SlotName,0));
 if(!Save||!IsValidSaveVersion(Save->SaveVersion))return false;
 if(Save->MoneyRupiah<0||!FMath::IsFinite(Save->DayMinutes)||Save->DayMinutes<0.f||Save->DayMinutes>=1440.f||
    !IsFiniteVector(Save->PlayerLocationCm)||static_cast<uint8>(Save->CurrentTool)>static_cast<uint8>(ESKTool::Bubu))return false;
 for(const FSKCatchResult& Catch:Save->Catches)if(!IsValidCatch(Catch))return false;
 for(const FVector& Location:Save->BubuLocationsCm)if(!IsFiniteVector(Location))return false;
 USKInventoryComponent* Inventory=Owner->FindComponentByClass<USKInventoryComponent>();
 USKFishingComponent* Fishing=Owner->FindComponentByClass<USKFishingComponent>();
 USKBubuComponent* Bubu=Owner->FindComponentByClass<USKBubuComponent>();
 USKMarketComponent* Market=Owner->FindComponentByClass<USKMarketComponent>();
 USKReputationMarketEventComponent* Reputation=Owner->FindComponentByClass<USKReputationMarketEventComponent>();
 USKDialogueQuestComponent* Quest=Owner->FindComponentByClass<USKDialogueQuestComponent>();
 if(!Inventory||!Fishing||!Bubu||!Quest)return false;
 for(const TPair<FName,int32>& Good:Save->Goods)if(Good.Key.IsNone()||Good.Value<0)return false;
 for(const TPair<FName,int32>& Entry:Save->Reputation)if(Entry.Key.IsNone()||Entry.Value<-100||Entry.Value>100)return false;
 TArray<FSKPlacedBubu> BubuState=Save->PlacedBubu;
 if(Save->SaveVersion<8){
  BubuState.Reserve(Save->BubuLocationsCm.Num());
  for(const FVector& Location:Save->BubuLocationsCm){FSKPlacedBubu Placed;Placed.LocationCm=Location;BubuState.Add(Placed);}
 }
 if(!Bubu->CanRestorePlaced(BubuState))return false;
 if(Save->SaveVersion>=9&&((Market&&!Market->CanRestoreStockState(Save->MarketStock))||
    (!Market&&Save->MarketStock.Num()>0)||(!Reputation&&Save->Reputation.Num()>0)))return false;
 if(Save->SaveVersion>=8){
  USKSaveIntegrityComponent* Integrity=Owner->FindComponentByClass<USKSaveIntegrityComponent>();
  if(!Integrity||!Quest||
     (Integrity->Checksum(Save->MoneyRupiah,Save->Catches.Num(),Save->SaveVersion)^static_cast<int64>(SaveDataChecksum(*Save)))!=Save->IntegrityChecksum||
     !Integrity->Verify(Save->MoneyRupiah,Save->Catches.Num(),Save->SaveVersion)||
     !Quest->CanRestoreSaveState(Save->QuestStates,Save->SaveVersion<9))return false;
 }
 if(!Owner->GetActorLocation().Equals(Save->PlayerLocationCm,KINDA_SMALL_NUMBER)&&
    !Owner->SetActorLocation(Save->PlayerLocationCm))return false;
 if(Save->SaveVersion>=8)Quest->RestoreSaveState(Save->QuestStates,Save->SaveVersion<9);
 else Quest->ResetSaveState();
 Inventory->RestoreState(Save->Catches,Save->MoneyRupiah);
 if(Save->SaveVersion>=9)
 {
  Inventory->Goods=Save->Goods;
  if(Market)Market->RestoreStockState(Save->MarketStock);
  if(Reputation)Reputation->Reputation=Save->Reputation;
 }
 else
 {
  if(Market)Market->ResetStockState();
  if(Reputation)Reputation->Reputation.Reset();
 }
 Fishing->RestoreToolForLoad(Save->CurrentTool);
 Bubu->RestorePlaced(BubuState);
 OutDayMinutes=Save->DayMinutes; return true;}
