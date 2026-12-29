#include "SKSaveManagerComponent.h"
#include "SKSaveGame.h"
#include "SKPlayerController.h"
#include "SKInventoryComponent.h"
#include "SKFishingComponent.h"
#include "SKBubuComponent.h"
#include "Narrative/SKDialogueQuestComponent.h"
#include "Narrative/SKStoryWorldComponent.h"
#include "System/SKSaveIntegrityComponent.h"
#include "SKMarketComponent.h"
#include "SKCraftingComponent.h"
#include "SKCharacterStatsComponent.h"
#include "Economy/SKToolShopUpgradeComponent.h"
#include "Ecology/SKRiverConservationComponent.h"
#include "Economy/SKReputationMarketEventComponent.h"
#include "System/SKPhotoEncyclopediaAchievementComponent.h"
#include "System/SKLocalizationAccessibilityComponent.h"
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
 if(Save.SaveVersion>=10)
 {
  TArray<FName> Names=Save.DiscoveredSpecies.Array();
  Names.Sort([](const FName& A,const FName& B){return A.ToString()<B.ToString();});
  for(const FName Name:Names)Data+=FString::Printf(TEXT("|D:%s"),*Name.ToString());
  Names=Save.VisitedRegions.Array();
  Names.Sort([](const FName& A,const FName& B){return A.ToString()<B.ToString();});
  for(const FName Name:Names)Data+=FString::Printf(TEXT("|V:%s"),*Name.ToString());
  TArray<FName> SpeciesKeys;Save.SpeciesCatchCounts.GetKeys(SpeciesKeys);
  SpeciesKeys.Sort([](const FName& A,const FName& B){return A.ToString()<B.ToString();});
  for(const FName Species:SpeciesKeys)Data+=FString::Printf(TEXT("|SC:%s:%d"),*Species.ToString(),Save.SpeciesCatchCounts.FindRef(Species));
  Names=Save.AchievementIds.Array();
  Names.Sort([](const FName& A,const FName& B){return A.ToString()<B.ToString();});
  for(const FName Name:Names)Data+=FString::Printf(TEXT("|A:%s"),*Name.ToString());
  Names=Save.ClaimedAchievementRewards.Array();
  Names.Sort([](const FName& A,const FName& B){return A.ToString()<B.ToString();});
  for(const FName Name:Names)Data+=FString::Printf(TEXT("|AR:%s"),*Name.ToString());
  Names=Save.ConservationEventIds.Array();
  Names.Sort([](const FName& A,const FName& B){return A.ToString()<B.ToString();});
  for(const FName Name:Names)Data+=FString::Printf(TEXT("|CE:%s"),*Name.ToString());
  Data+=FString::Printf(TEXT("|S:%d:%d:%d:%d:%d:%d:%s:%.9g:%d:%d:%d:%d:%d:%d"),
   Save.PhotoCount,Save.QuestsCompleted,Save.MarketSales,Save.ConservationActions,
   Save.BubuCatches,Save.Language==TEXT("en")?1:0, *Save.Language.ToString(), Save.TextScale,
   Save.bHighContrast?1:0,Save.bOneHand?1:0,Save.bReduceMotion?1:0,
   Save.bSubtitles?1:0,Save.bVibration?1:0,Save.bBatterySaver?1:0);
 }
 if(Save.SaveVersion>=11)
 {
  TArray<FName> Names;
  TArray<ESKMaterial> Materials;Save.CraftingMaterials.GetKeys(Materials);
  Materials.Sort([](ESKMaterial A,ESKMaterial B){return static_cast<uint8>(A)<static_cast<uint8>(B);});
  for(ESKMaterial Material:Materials)
   Data+=FString::Printf(TEXT("|CM:%d:%d"),static_cast<uint8>(Material),Save.CraftingMaterials.FindRef(Material));
  TArray<FName> Keys;Save.CraftedItems.GetKeys(Keys);
  Keys.Sort([](const FName& A,const FName& B){return A.ToString()<B.ToString();});
  for(FName Key:Keys)Data+=FString::Printf(TEXT("|CI:%s:%d"),*Key.ToString(),Save.CraftedItems.FindRef(Key));
  for(FName Recipe:Save.CraftQueue)Data+=FString::Printf(TEXT("|CQ:%s"),*Recipe.ToString());
  Data+=FString::Printf(TEXT("|CA:%s:%.9g"),*Save.ActiveCraft.ToString(),Save.CraftSecondsRemaining);
  Keys.Reset();Save.BoatUpgradeLevels.GetKeys(Keys);
  Keys.Sort([](const FName& A,const FName& B){return A.ToString()<B.ToString();});
  for(FName Key:Keys)Data+=FString::Printf(TEXT("|BU:%s:%d"),*Key.ToString(),Save.BoatUpgradeLevels.FindRef(Key));
  Keys.Reset();Save.ConservationQuality.GetKeys(Keys);
  Keys.Sort([](const FName& A,const FName& B){return A.ToString()<B.ToString();});
  for(FName Key:Keys)Data+=FString::Printf(TEXT("|WQ:%s:%.9g"),*Key.ToString(),Save.ConservationQuality.FindRef(Key));
  Keys.Reset();Save.ConservationTrash.GetKeys(Keys);
  Keys.Sort([](const FName& A,const FName& B){return A.ToString()<B.ToString();});
  for(FName Key:Keys)Data+=FString::Printf(TEXT("|CT:%s:%d"),*Key.ToString(),Save.ConservationTrash.FindRef(Key));
  Keys.Reset();Save.ConservationTrees.GetKeys(Keys);
  Keys.Sort([](const FName& A,const FName& B){return A.ToString()<B.ToString();});
  for(FName Key:Keys)Data+=FString::Printf(TEXT("|TR:%s:%d"),*Key.ToString(),Save.ConservationTrees.FindRef(Key));
  Names=Save.ConservationEventIdsV11.Array();
  Names.Sort([](const FName& A,const FName& B){return A.ToString()<B.ToString();});
  for(FName Name:Names)Data+=FString::Printf(TEXT("|CE11:%s"),*Name.ToString());
  Data+=FString::Printf(TEXT("|CST:%.9g:%.9g:%.9g:%.9g:%d:%d:%d"),
   Save.CharacterStats.Stamina,Save.CharacterStats.Hunger,Save.CharacterStats.SwimSpeed,
   Save.CharacterStats.CarryCapacityKg,Save.CharacterStats.Level,Save.CharacterStats.Experience,
   Save.bNeedsEnabled?1:0);
  Data+=FString::Printf(TEXT("|CON:%d:%d"),Save.TrashCollected,Save.TreesPlanted);
 }
  if(Save.SaveVersion>=12)
  {
   const FSKStoryWorldSaveState& Story=Save.StoryWorldState;
   Data+=FString::Printf(TEXT("|ST:%s:%s:%d:%d:%d:%d:%d"),
    *Story.CurrentNodeId.ToString(),*Story.EndingId.ToString(),Story.ReputationScore,
    Story.ConservationScore,Story.EconomyScore,Story.CompletedQuestCount,Story.NewGamePlusCount);
   TArray<FName> Names=Story.CompletedNodeIds.Array();
   Names.Sort([](const FName& A,const FName& B){return A.ToString()<B.ToString();});
   for(FName Name:Names)Data+=FString::Printf(TEXT("|SN:%s"),*Name.ToString());
   Names=Story.StoryFlags.Array();
   Names.Sort([](const FName& A,const FName& B){return A.ToString()<B.ToString();});
   for(FName Name:Names)Data+=FString::Printf(TEXT("|SF:%s"),*Name.ToString());
   Names=Story.JournalEntryIds.Array();
   Names.Sort([](const FName& A,const FName& B){return A.ToString()<B.ToString();});
   for(FName Name:Names)Data+=FString::Printf(TEXT("|SJ:%s"),*Name.ToString());
   Names=Story.MemoryIds.Array();
   Names.Sort([](const FName& A,const FName& B){return A.ToString()<B.ToString();});
   for(FName Name:Names)Data+=FString::Printf(TEXT("|SM:%s"),*Name.ToString());
   Names=Story.CompletedWorldEventIds.Array();
   Names.Sort([](const FName& A,const FName& B){return A.ToString()<B.ToString();});
   for(FName Name:Names)Data+=FString::Printf(TEXT("|SE:%s"),*Name.ToString());
   Names.Reset();Story.ChoiceCounts.GetKeys(Names);
   Names.Sort([](const FName& A,const FName& B){return A.ToString()<B.ToString();});
   for(FName Name:Names)Data+=FString::Printf(TEXT("|SC:%s:%d"),*Name.ToString(),Story.ChoiceCounts.FindRef(Name));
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
 USKStoryWorldComponent* StoryWorld=Owner->FindComponentByClass<USKStoryWorldComponent>();
 USKInventoryComponent* Inv=Owner->FindComponentByClass<USKInventoryComponent>();
 USKFishingComponent* Fish=Owner->FindComponentByClass<USKFishingComponent>();
 USKBubuComponent* Bubu=Owner->FindComponentByClass<USKBubuComponent>();
 USKMarketComponent* Market=Owner->FindComponentByClass<USKMarketComponent>();
 USKReputationMarketEventComponent* Reputation=Owner->FindComponentByClass<USKReputationMarketEventComponent>();
 USKSaveIntegrityComponent* Integrity=Owner->FindComponentByClass<USKSaveIntegrityComponent>();
 USKPhotoEncyclopediaAchievementComponent* Achievements=Owner->FindComponentByClass<USKPhotoEncyclopediaAchievementComponent>();
 USKLocalizationAccessibilityComponent* Accessibility=Owner->FindComponentByClass<USKLocalizationAccessibilityComponent>();
 USKCraftingComponent* Crafting=Owner->FindComponentByClass<USKCraftingComponent>();
 USKToolShopUpgradeComponent* ToolShop=Owner->FindComponentByClass<USKToolShopUpgradeComponent>();
 USKRiverConservationComponent* Conservation=Owner->FindComponentByClass<USKRiverConservationComponent>();
 USKCharacterStatsComponent* CharacterStats=Owner->FindComponentByClass<USKCharacterStatsComponent>();
 if(!Quest||!StoryWorld||!Inv||!Fish||!Bubu||!Integrity||!Achievements||!Accessibility||
    !Crafting||!ToolShop||!Conservation||!CharacterStats||
    static_cast<uint8>(Fish->CurrentTool)>static_cast<uint8>(ESKTool::Bubu)||Inv->MoneyRupiah<0)return false;
 for(const FSKCatchResult& Catch:Inv->Catches)if(!IsValidCatch(Catch))return false;
 for(const TPair<FName,int32>& Good:Inv->Goods)if(Good.Key.IsNone()||Good.Value<0)return false;
 Save->MoneyRupiah=Inv->MoneyRupiah;Save->Catches=Inv->Catches;Save->CurrentTool=Fish->CurrentTool;
 if(!Bubu->CanRestorePlaced(Bubu->Placed))return false;
 Save->PlacedBubu=Bubu->Placed;
 Save->PlayerLocationCm=Owner->GetActorLocation(); Save->DayMinutes=DayMinutes; Save->SaveVersion=12;
 Save->Goods=Inv->Goods;
 if(Reputation)Save->Reputation=Reputation->Reputation;
 if(Market)Save->MarketStock=Market->GetStockState();
 for(const TPair<FName,int32>& Entry:Save->Reputation)if(Entry.Key.IsNone()||Entry.Value<-100||Entry.Value>100)return false;
 Save->QuestStates=Quest->GetSaveState();
 if(!Quest->CanRestoreSaveState(Save->QuestStates))return false;
 StoryWorld->ExportSaveState(Save->StoryWorldState);
 if(!StoryWorld->CanRestoreSaveState(Save->StoryWorldState))return false;
 Save->DiscoveredSpecies=Achievements->Discovered;Save->AchievementIds=Achievements->Achievements;
 Save->VisitedRegions=Achievements->VisitedRegions;
 Save->SpeciesCatchCounts=Achievements->SpeciesCatchCounts;
 Save->ClaimedAchievementRewards=Achievements->ClaimedRewards;
 Save->ConservationEventIds=Achievements->ConservationEventIds;
 Save->PhotoCount=Achievements->Photos;Save->QuestsCompleted=Achievements->QuestsCompleted;
 Save->MarketSales=Achievements->MarketSales;Save->ConservationActions=Achievements->ConservationActions;
 Save->BubuCatches=Achievements->BubuCatches;
 Save->Language=Accessibility->Language;Save->TextScale=Accessibility->TextScale;
 Save->bHighContrast=Accessibility->bHighContrast;Save->bOneHand=Accessibility->bOneHand;
 Save->bReduceMotion=Accessibility->bReduceMotion;Save->bSubtitles=Accessibility->bSubtitles;
 Save->bVibration=Accessibility->bVibration;Save->bBatterySaver=Accessibility->bBatterySaver;
 Crafting->ExportState(Save->CraftingMaterials,Save->CraftedItems,Save->CraftQueue,
  Save->ActiveCraft,Save->CraftSecondsRemaining);
 Save->BoatUpgradeLevels=ToolShop->Levels;
 Conservation->ExportState(Save->ConservationQuality,Save->ConservationTrash,
  Save->ConservationTrees,Save->ConservationEventIdsV11,Save->TrashCollected,Save->TreesPlanted);
 Save->CharacterStats=CharacterStats->Stats;Save->bNeedsEnabled=CharacterStats->bNeedsEnabled;
 if(!Crafting->CanRestoreState(Save->CraftingMaterials,Save->CraftedItems,Save->CraftQueue,
    Save->ActiveCraft,Save->CraftSecondsRemaining)||
    !Conservation->CanRestoreState(Save->ConservationQuality,Save->ConservationTrash,
    Save->ConservationTrees,Save->ConservationEventIdsV11,Save->TrashCollected,Save->TreesPlanted)||
    !FMath::IsFinite(Save->CharacterStats.Stamina)||Save->CharacterStats.Stamina<0||Save->CharacterStats.Stamina>100||
    !FMath::IsFinite(Save->CharacterStats.Hunger)||Save->CharacterStats.Hunger<0||Save->CharacterStats.Hunger>100||
    !FMath::IsFinite(Save->CharacterStats.SwimSpeed)||Save->CharacterStats.SwimSpeed<=0||
    !FMath::IsFinite(Save->CharacterStats.CarryCapacityKg)||Save->CharacterStats.CarryCapacityKg<=0||
    Save->CharacterStats.Level<1||Save->CharacterStats.Experience<0)return false;
 for(const TPair<ESKMaterial,int32>& Material:Save->CraftingMaterials)
  if(static_cast<uint8>(Material.Key)>static_cast<uint8>(ESKMaterial::IkanAsap))return false;
 for(const TPair<FName,int32>& Upgrade:Save->BoatUpgradeLevels)
  if(Upgrade.Key.IsNone()||!ToolShop->UpgradeDefinitions.Contains(Upgrade.Key)||
     Upgrade.Value<0||Upgrade.Value>ToolShop->MaxLevel)return false;
 if(Save->PhotoCount<0||Save->QuestsCompleted<0||Save->MarketSales<0||Save->ConservationActions<0||Save->BubuCatches<0||
    (Save->Language!=TEXT("id")&&Save->Language!=TEXT("en"))||!FMath::IsFinite(Save->TextScale)||
    Save->TextScale<1.f||Save->TextScale>1.5f)return false;
 for(FName Id:Save->DiscoveredSpecies)if(Id.IsNone())return false;
 for(FName Id:Save->VisitedRegions)if(Id.IsNone())return false;
 for(const TPair<FName,int32>& Entry:Save->SpeciesCatchCounts)if(Entry.Key.IsNone()||Entry.Value<0)return false;
 for(FName Id:Save->AchievementIds)if(Id.IsNone())return false;
 for(FName Id:Save->ClaimedAchievementRewards)if(Id.IsNone()||!Save->AchievementIds.Contains(Id))return false;
 for(FName Id:Save->ConservationEventIds)if(Id.IsNone())return false;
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
 USKStoryWorldComponent* StoryWorld=Owner->FindComponentByClass<USKStoryWorldComponent>();
 USKPhotoEncyclopediaAchievementComponent* Achievements=Owner->FindComponentByClass<USKPhotoEncyclopediaAchievementComponent>();
 USKLocalizationAccessibilityComponent* Accessibility=Owner->FindComponentByClass<USKLocalizationAccessibilityComponent>();
 USKCraftingComponent* Crafting=Owner->FindComponentByClass<USKCraftingComponent>();
 USKToolShopUpgradeComponent* ToolShop=Owner->FindComponentByClass<USKToolShopUpgradeComponent>();
 USKRiverConservationComponent* Conservation=Owner->FindComponentByClass<USKRiverConservationComponent>();
 USKCharacterStatsComponent* CharacterStats=Owner->FindComponentByClass<USKCharacterStatsComponent>();
 if(!Inventory||!Fishing||!Bubu||!Quest||!Achievements||!Accessibility||
    (Save->SaveVersion>=12&&!StoryWorld)||
    (Save->SaveVersion>=11&&(!Crafting||!ToolShop||!Conservation||!CharacterStats)))return false;
 for(const TPair<FName,int32>& Good:Save->Goods)if(Good.Key.IsNone()||Good.Value<0)return false;
 for(const TPair<FName,int32>& Entry:Save->Reputation)if(Entry.Key.IsNone()||Entry.Value<-100||Entry.Value>100)return false;
 if(Save->SaveVersion>=10)
 {
  if(Save->PhotoCount<0||Save->QuestsCompleted<0||Save->MarketSales<0||Save->ConservationActions<0||Save->BubuCatches<0||
     (Save->Language!=TEXT("id")&&Save->Language!=TEXT("en"))||!FMath::IsFinite(Save->TextScale)||
     Save->TextScale<1.f||Save->TextScale>1.5f)return false;
  for(FName Id:Save->DiscoveredSpecies)if(Id.IsNone())return false;
  for(FName Id:Save->VisitedRegions)if(Id.IsNone())return false;
  for(const TPair<FName,int32>& Entry:Save->SpeciesCatchCounts)if(Entry.Key.IsNone()||Entry.Value<0)return false;
  for(FName Id:Save->AchievementIds)if(Id.IsNone())return false;
  for(FName Id:Save->ClaimedAchievementRewards)if(Id.IsNone()||!Save->AchievementIds.Contains(Id))return false;
  for(FName Id:Save->ConservationEventIds)if(Id.IsNone())return false;
 }
 if(Save->SaveVersion>=11)
 {
  if(!Crafting->CanRestoreState(Save->CraftingMaterials,Save->CraftedItems,Save->CraftQueue,
      Save->ActiveCraft,Save->CraftSecondsRemaining)||
     !Conservation->CanRestoreState(Save->ConservationQuality,Save->ConservationTrash,
      Save->ConservationTrees,Save->ConservationEventIdsV11,Save->TrashCollected,Save->TreesPlanted)||
     !FMath::IsFinite(Save->CharacterStats.Stamina)||Save->CharacterStats.Stamina<0||Save->CharacterStats.Stamina>100||
     !FMath::IsFinite(Save->CharacterStats.Hunger)||Save->CharacterStats.Hunger<0||Save->CharacterStats.Hunger>100||
     !FMath::IsFinite(Save->CharacterStats.SwimSpeed)||Save->CharacterStats.SwimSpeed<=0||
     !FMath::IsFinite(Save->CharacterStats.CarryCapacityKg)||Save->CharacterStats.CarryCapacityKg<=0||
     Save->CharacterStats.Level<1||Save->CharacterStats.Experience<0)return false;
  for(const TPair<ESKMaterial,int32>& Entry:Save->CraftingMaterials)
   if(static_cast<uint8>(Entry.Key)>static_cast<uint8>(ESKMaterial::IkanAsap))return false;
  for(const TPair<FName,int32>& Upgrade:Save->BoatUpgradeLevels)
   if(Upgrade.Key.IsNone()||!ToolShop->UpgradeDefinitions.Contains(Upgrade.Key)||
      Upgrade.Value<0||Upgrade.Value>ToolShop->MaxLevel)return false;
 }
 if(Save->SaveVersion>=12&&!StoryWorld->CanRestoreSaveState(Save->StoryWorldState))return false;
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
 if(Save->SaveVersion>=11)
 {
  if(!Crafting->RestoreState(Save->CraftingMaterials,Save->CraftedItems,Save->CraftQueue,
      Save->ActiveCraft,Save->CraftSecondsRemaining)||
     !Conservation->RestoreState(Save->ConservationQuality,Save->ConservationTrash,
      Save->ConservationTrees,Save->ConservationEventIdsV11,Save->TrashCollected,Save->TreesPlanted))return false;
  ToolShop->Levels=Save->BoatUpgradeLevels;CharacterStats->Stats=Save->CharacterStats;
  CharacterStats->bNeedsEnabled=Save->bNeedsEnabled;CharacterStats->SetRestingAtDock(false);
  if(ASKPlayerController* PlayerController=Cast<ASKPlayerController>(
      UGameplayStatics::GetPlayerController(Owner->GetWorld(),0)))
   PlayerController->RefreshBoatUpgradeEffects();
 }
 if(Save->SaveVersion>=8)Quest->RestoreSaveState(Save->QuestStates,Save->SaveVersion<9);
 else Quest->ResetSaveState();
 if(Save->SaveVersion>=12)StoryWorld->RestoreSaveState(Save->StoryWorldState);
 else if(StoryWorld)StoryWorld->ResetSaveState();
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
 if(Save->SaveVersion>=10)
 {
  Achievements->Discovered=Save->DiscoveredSpecies;Achievements->VisitedRegions=Save->VisitedRegions;Achievements->SpeciesCatchCounts=Save->SpeciesCatchCounts;Achievements->Achievements=Save->AchievementIds;
  Achievements->ClaimedRewards=Save->ClaimedAchievementRewards;
  Achievements->ConservationEventIds=Save->ConservationEventIds;
  Achievements->Photos=Save->PhotoCount;Achievements->QuestsCompleted=Save->QuestsCompleted;
  Achievements->MarketSales=Save->MarketSales;Achievements->ConservationActions=Save->ConservationActions;
  Achievements->BubuCatches=Save->BubuCatches;
  Accessibility->SetLanguage(Save->Language);
  Accessibility->SetAccessibility(Save->TextScale,Save->bHighContrast,Save->bReduceMotion,
   Save->bSubtitles,Save->bVibration,Save->bOneHand,Save->bBatterySaver);
 }
 Fishing->RestoreToolForLoad(Save->CurrentTool);
 Bubu->RestorePlaced(BubuState);
 OutDayMinutes=Save->DayMinutes; return true;}
