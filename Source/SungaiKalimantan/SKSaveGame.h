#pragma once
#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "SKTypes.h"
#include "SKTypesStage3.h"
#include "SKBubuComponent.h"
#include "Narrative/SKDialogueQuestComponent.h"
#include "Narrative/SKStoryWorldComponent.h"
#include "SKMarketComponent.h"
#include "Economy/SKReputationMarketEventComponent.h"
#include "System/SKPhotoEncyclopediaAchievementComponent.h"
#include "SKSaveGame.generated.h"
/** Save versi 12: progres cerita, event dunia, kenangan, dan gameplay tahap sebelumnya. */
UCLASS(Blueprintable) class SUNGAIKALIMANTAN_API USKSaveGame:public USaveGame{GENERATED_BODY() public:
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan") int32 MoneyRupiah=0;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan") TArray<FSKCatchResult> Catches;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan") FVector PlayerLocationCm=FVector::ZeroVector;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan") ESKTool CurrentTool=ESKTool::Pancing;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan") float DayMinutes=440.f;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan") TArray<FVector> BubuLocationsCm;
 UPROPERTY() TArray<FSKPlacedBubu> PlacedBubu;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan") int32 SaveVersion=12;
 UPROPERTY() TArray<FSKDialogueQuestSaveState> QuestStates;
 UPROPERTY() TMap<FName,int32> Goods;
 UPROPERTY() TMap<FName,int32> MarketStock;
 UPROPERTY() TMap<FName,int32> Reputation;
 UPROPERTY() int64 IntegrityChecksum=0;
 UPROPERTY() TSet<FName> DiscoveredSpecies;
 UPROPERTY() TSet<FName> VisitedRegions;
 UPROPERTY() TMap<FName,int32> SpeciesCatchCounts;
 UPROPERTY() TSet<FName> AchievementIds;
 UPROPERTY() TSet<FName> ClaimedAchievementRewards;
 UPROPERTY() int32 PhotoCount=0;
 UPROPERTY() int32 QuestsCompleted=0;
 UPROPERTY() int32 MarketSales=0;
 UPROPERTY() int32 ConservationActions=0;
 UPROPERTY() int32 BubuCatches=0;
 UPROPERTY() TSet<FName> ConservationEventIds;
 UPROPERTY() FName Language=TEXT("id");
 UPROPERTY() float TextScale=1.f;
 UPROPERTY() bool bHighContrast=false;
 UPROPERTY() bool bOneHand=false;
 UPROPERTY() bool bReduceMotion=false;
 UPROPERTY() bool bSubtitles=true;
 UPROPERTY() bool bVibration=true;
 UPROPERTY() bool bBatterySaver=false;
 UPROPERTY() TMap<ESKMaterial,int32> CraftingMaterials;
 UPROPERTY() TMap<FName,int32> CraftedItems;
 UPROPERTY() TArray<FName> CraftQueue;
 UPROPERTY() FName ActiveCraft;
 UPROPERTY() float CraftSecondsRemaining=0.f;
 UPROPERTY() TMap<FName,int32> BoatUpgradeLevels;
 UPROPERTY() TMap<FName,float> ConservationQuality;
 UPROPERTY() TMap<FName,int32> ConservationTrash;
 UPROPERTY() TMap<FName,int32> ConservationTrees;
 UPROPERTY() TSet<FName> ConservationEventIdsV11;
 UPROPERTY() int32 TrashCollected=0;
 UPROPERTY() int32 TreesPlanted=0;
 UPROPERTY() FSKCharacterStats CharacterStats;
 UPROPERTY() bool bNeedsEnabled=true;
 UPROPERTY() FSKStoryWorldSaveState StoryWorldState;
};
