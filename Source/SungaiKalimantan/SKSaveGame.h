#pragma once
#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "SKTypes.h"
#include "SKBubuComponent.h"
#include "Narrative/SKDialogueQuestComponent.h"
#include "SKMarketComponent.h"
#include "Economy/SKReputationMarketEventComponent.h"
#include "SKSaveGame.generated.h"
/** Save versi 8: state gameplay inti dan progres quest. */
UCLASS(Blueprintable) class SUNGAIKALIMANTAN_API USKSaveGame:public USaveGame{GENERATED_BODY() public:
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan") int32 MoneyRupiah=0;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan") TArray<FSKCatchResult> Catches;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan") FVector PlayerLocationCm=FVector::ZeroVector;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan") ESKTool CurrentTool=ESKTool::Pancing;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan") float DayMinutes=440.f;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan") TArray<FVector> BubuLocationsCm;
 UPROPERTY() TArray<FSKPlacedBubu> PlacedBubu;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan") int32 SaveVersion=9;
 UPROPERTY() TArray<FSKDialogueQuestSaveState> QuestStates;
 UPROPERTY() TMap<FName,int32> Goods;
 UPROPERTY() TMap<FName,int32> MarketStock;
 UPROPERTY() TMap<FName,int32> Reputation;
 UPROPERTY() int64 IntegrityChecksum=0;
};
