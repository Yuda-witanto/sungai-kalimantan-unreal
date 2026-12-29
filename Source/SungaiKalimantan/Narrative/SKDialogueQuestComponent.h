#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SKDialogueQuestComponent.generated.h"
class USKInventoryComponent;
UENUM(BlueprintType) enum class ESKDialogueQuestState:uint8{Locked,Available,Active,ReadyToClaim,Completed};
USTRUCT(BlueprintType) struct FSKDialogueQuestObjective{
 GENERATED_BODY()
 UPROPERTY(EditAnywhere,BlueprintReadWrite) FName SpeciesId;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) int32 RequiredCount=1;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) float MinRain01=0.f;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) float MinFlowSpeedCmPerSec=0.f;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) float MaxFlowSpeedCmPerSec=300.f;
};
USTRUCT(BlueprintType) struct FSKDialogueQuestSaveState{
 GENERATED_BODY()
 UPROPERTY() FName Id;
 UPROPERTY() ESKDialogueQuestState State=ESKDialogueQuestState::Available;
 UPROPERTY() int32 Progress=0;
 UPROPERTY() int32 ObjectiveIndex=0;
};
USTRUCT(BlueprintType) struct FSKDialogueQuest{
 GENERATED_BODY()
 UPROPERTY(EditAnywhere,BlueprintReadWrite) FName Id;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) FText Title;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) FText TitleEn;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) FName GiverNpc;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) FName RequiredSpecies;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) int32 RequiredCount=1;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) TArray<FName> PrerequisiteIds;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) TArray<FSKDialogueQuestObjective> Objectives;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) int32 RewardRupiah=0;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) int32 RewardXP=0;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) FName ReputationVillage=TEXT("KampungLanting");
 UPROPERTY(EditAnywhere,BlueprintReadWrite) int32 RewardReputation=1;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) TArray<FText> OfferLines;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) TArray<FText> ProgressLines;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) TArray<FText> CompleteLines;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) TArray<FText> LowReputationLines;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) TArray<FText> HighReputationLines;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) TArray<FText> OfferLinesEn;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) TArray<FText> ProgressLinesEn;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) TArray<FText> CompleteLinesEn;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) TArray<FText> LowReputationLinesEn;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) TArray<FText> HighReputationLinesEn;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) int32 ReputationThreshold=10;
 UPROPERTY(BlueprintReadOnly) ESKDialogueQuestState State=ESKDialogueQuestState::Available;
 UPROPERTY(BlueprintReadOnly) int32 Progress=0;
 UPROPERTY(BlueprintReadOnly) int32 ObjectiveIndex=0;
};
/** Dialog + quest desa playable: terima, progres tangkapan spesies,
 *  klaim rupiah/XP sekali saja. Data cermin Content/Data/dialogue_quests.json. */
UCLASS(ClassGroup=(SungaiKalimantan),meta=(BlueprintSpawnableComponent))
class SUNGAIKALIMANTAN_API USKDialogueQuestComponent:public UActorComponent{
 GENERATED_BODY() public:
 DECLARE_MULTICAST_DELEGATE(FOnQuestChanged);
 FOnQuestChanged OnQuestChanged;
 DECLARE_MULTICAST_DELEGATE_OneParam(FOnQuestRewardClaimed,FName);
 FOnQuestRewardClaimed OnQuestRewardClaimed;
 DECLARE_MULTICAST_DELEGATE_TwoParams(FOnDialogueLine,FName,const FText&);
 FOnDialogueLine OnDialogueLine;
 USKDialogueQuestComponent();
 virtual void BeginPlay() override;
 UPROPERTY(BlueprintReadOnly) TArray<FSKDialogueQuest> Quests;
 UPROPERTY(BlueprintReadOnly) float CurrentRain01=0.f;
 UPROPERTY(BlueprintReadOnly) float CurrentFlowSpeedCmPerSec=0.f;
 UFUNCTION(BlueprintCallable) void SetEnvironmentalConditions(float Rain01,float FlowSpeedCmPerSec);
 UFUNCTION(BlueprintCallable) bool AcceptQuest(FName Id);
 UFUNCTION(BlueprintCallable) int32 RecordCatch(FName Species,int32 Count=1);
 UFUNCTION(BlueprintCallable) bool ClaimQuest(FName Id,int32& OutRupiah,int32& OutXP);
 UFUNCTION(BlueprintCallable) FText NextLine(FName Id) const;
 UFUNCTION(BlueprintCallable) FText NextLineForReputation(FName Id,int32 Reputation) const;
 UFUNCTION(BlueprintCallable) bool ClaimQuestReward(FName Id,USKInventoryComponent* Inventory,int32& OutXP);
 UFUNCTION(BlueprintPure) ESKDialogueQuestState StateOf(FName Id) const;
 UFUNCTION(BlueprintPure) FText GetTrackerText() const;
 TArray<FSKDialogueQuestSaveState> GetSaveState() const;
 bool CanRestoreSaveState(const TArray<FSKDialogueQuestSaveState>& SaveState,bool bLegacyFormat=false) const;
 bool RestoreSaveState(const TArray<FSKDialogueQuestSaveState>& SaveState,bool bLegacyFormat=false);
 void ResetSaveState();
 bool LoadQuestsJson(const FString& Json,const FString& NpcJson=FString());
private: FSKDialogueQuest* Find(FName Id); const FSKDialogueQuest* Find(FName Id) const;
};
