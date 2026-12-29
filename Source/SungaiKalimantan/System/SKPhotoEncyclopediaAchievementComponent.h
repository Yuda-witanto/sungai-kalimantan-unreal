#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"

#include "SKPhotoEncyclopediaAchievementComponent.generated.h"
/** Foto mode, ensiklopedia spesies, achievement. */
UCLASS(ClassGroup=(SungaiKalimantan),meta=(BlueprintSpawnableComponent))
class USKPhotoEncyclopediaAchievementComponent : public UActorComponent
{ GENERATED_BODY()
public:
 USKPhotoEncyclopediaAchievementComponent();
 virtual void BeginPlay() override;

 UPROPERTY(BlueprintReadOnly) TSet<FName> Discovered; UPROPERTY(BlueprintReadOnly) TSet<FName> VisitedRegions;
 UPROPERTY(BlueprintReadOnly) TMap<FName,int32> SpeciesCatchCounts;
 UPROPERTY(BlueprintReadOnly) TSet<FName> Achievements; UPROPERTY(BlueprintReadOnly) int32 Photos=0;
 UFUNCTION(BlueprintCallable) bool Discover(FName Species); UFUNCTION(BlueprintCallable) void TakePhoto(); UFUNCTION(BlueprintCallable) bool Unlock(FName Id);
 UPROPERTY(BlueprintReadOnly) int32 QuestsCompleted=0;
 UPROPERTY(BlueprintReadOnly) int32 MarketSales=0;
 UPROPERTY(BlueprintReadOnly) int32 ConservationActions=0;
 UPROPERTY(BlueprintReadOnly) int32 BubuCatches=0;
 UPROPERTY(BlueprintReadOnly) TSet<FName> ConservationEventIds;
 UFUNCTION(BlueprintCallable) bool RecordQuestCompleted();
 UFUNCTION(BlueprintCallable) bool RecordMarketSale();
 UFUNCTION(BlueprintCallable) bool RecordConservationAction(FName ActionId);
 UFUNCTION(BlueprintCallable) bool RecordExploration(FName Region);
 UFUNCTION(BlueprintCallable) bool RecordSpeciesCatch(FName Species);
 UFUNCTION(BlueprintCallable) bool RecordBubuCatch(int32 Count);
 UFUNCTION(BlueprintCallable) bool ClaimReward(FName Id,int32& MoneyRupiah);
 bool LoadAchievementsJson(const FString& Json);
 UPROPERTY(BlueprintReadOnly) TSet<FName> ClaimedRewards;

private:
 TMap<FName,int32> Rewards;
 TMap<FName,int32> Thresholds;
 void UnlockAtThreshold(FName Id,int32 Count,int32 DefaultThreshold);

};
