#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SKTypes.h"
#include "SKFishingSessionComponent.generated.h"
class USKLineTensionComponent; class USKInventoryComponent; class USKMarketComponent;
class USKHabitatSpawnSubsystem;
class ASKDayWeatherManager;
struct FSKHabitatQuery;
UENUM(BlueprintType) enum class ESKFishingPhase:uint8{Idle,Casting,Drifting,Bite,Fight,Caught,Escaped};

USTRUCT(BlueprintType)
struct FSKFishingSpotDefinition
{
 GENERATED_BODY()
 UPROPERTY(BlueprintReadOnly) FName Id;
 UPROPERTY(BlueprintReadOnly) FName Region;
 UPROPERTY(BlueprintReadOnly) TArray<FName> Species;
 UPROPERTY(BlueprintReadOnly) FVector2D Hours=FVector2D(0.f,24.f);
 UPROPERTY(BlueprintReadOnly) FVector2D Rain=FVector2D(0.f,1.f);
 UPROPERTY(BlueprintReadOnly) float Activity=1.f;
};

USTRUCT()
struct FSKFishingSpeciesDefinition
{
 GENERATED_BODY()
 UPROPERTY() FName Id;
 UPROPERTY() FText Name;
 UPROPERTY() ESKCatchCategory Category=ESKCatchCategory::Ikan;
 UPROPERTY() float MinWeightKg=0.1f;
 UPROPERTY() float MaxWeightKg=1.f;
 UPROPERTY() int32 PricePerKg=0;
 UPROPERTY() bool bRare=false;
};
/** Tahap 7: satu siklus mancing playable cast->drift arus->bite habitat->fight tension->catch->inventory->jual. */
UCLASS(ClassGroup=(SungaiKalimantan),meta=(BlueprintSpawnableComponent))
class SUNGAIKALIMANTAN_API USKFishingSessionComponent:public UActorComponent{GENERATED_BODY() public:
 USKFishingSessionComponent();
 virtual void BeginPlay() override;
 virtual void TickComponent(float DeltaTime,ELevelTick TickType,FActorComponentTickFunction* ThisTickFunction) override;
 UPROPERTY(BlueprintReadOnly,Category="SungaiKalimantan|Fishing") ESKFishingPhase Phase=ESKFishingPhase::Idle;
 UPROPERTY(BlueprintReadOnly,Category="SungaiKalimantan|Fishing") FVector BaitLocationCm=FVector::ZeroVector;
 UPROPERTY(BlueprintReadOnly,Category="SungaiKalimantan|Fishing") FSKCatchResult PendingCatch;
 UPROPERTY(BlueprintReadOnly,Category="SungaiKalimantan|Fishing") float FishDistanceM=0.f;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan|Fishing") float TimeOfDayHours=7.f;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan|Fishing") float RainIntensity01=0.f;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan|Fishing") int32 SessionSeed=20261230;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan|Fishing") float HookWindowStart=0.3f;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan|Fishing") float HookWindowEnd=0.7f;
 UPROPERTY(BlueprintReadOnly,Category="SungaiKalimantan|Fishing") TArray<FSKFishingSpotDefinition> FishingSpots;
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan|Fishing") bool BeginCast(const FVector& TargetCm);
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan|Fishing") bool Hook();
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan|Fishing") bool HookAtTiming(float Timing01);
 UFUNCTION(BlueprintPure,Category="SungaiKalimantan|Fishing") float HookTiming01() const;
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan|Fishing") void SetReleaseNextCatch(bool bRelease);
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan|Fishing") bool LoadFishingSpotsJson(const FString& Json);
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan|Fishing") bool LoadSpeciesJson(const FString& Json);
 /** Reel01 0..1 dari tahan tombol sentuh; tegangan terlalu tinggi = senar putus. */
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan|Fishing") void SetReelInput(float Reel01);
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan|Fishing") int32 SellAllAtMarket(USKMarketComponent* Market);
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan|Fishing") void Cancel();
 static FSKCatchResult MakeCatch(FName SpeciesId,int32 Seed);
 static float BiteDelaySeconds(float HabitatWeight,float ActivityFactor);
 static bool FightStep(float& DistanceM,float& Stamina01,float Reel01,float TensionN,float MaxTensionN,float DeltaSeconds);
 DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPhaseChanged,ESKFishingPhase,NewPhase);
 UPROPERTY(BlueprintAssignable,Category="SungaiKalimantan|Fishing") FOnPhaseChanged OnPhaseChanged;
 DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSessionCaught,const FSKCatchResult&,Catch);
 UPROPERTY(BlueprintAssignable,Category="SungaiKalimantan|Fishing") FOnSessionCaught OnSessionCaught;
 DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnSessionEscaped);
 UPROPERTY(BlueprintAssignable,Category="SungaiKalimantan|Fishing") FOnSessionEscaped OnSessionEscaped;
 DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSessionReleased,const FSKCatchResult&,Catch);
 UPROPERTY(BlueprintAssignable,Category="SungaiKalimantan|Fishing") FOnSessionReleased OnSessionReleased;
private:
 float Timer=0.f; float BiteElapsed=0.f; float Reel01=0.f; float FishStamina01=1.f; int32 CastCount=0;
 bool bReleaseNextCatch=false;
 TMap<FName,FSKFishingSpeciesDefinition> SpeciesData;
 UPROPERTY() TObjectPtr<USKLineTensionComponent> Line;
 UPROPERTY() TObjectPtr<ASKDayWeatherManager> DayWeatherManager;
 void SetPhase(ESKFishingPhase P); USKInventoryComponent* Inventory() const;
 FName PickSpotSpecies(const FSKFishingSpotDefinition& Spot,const FSKHabitatQuery& Query,int32 Seed,
  const USKHabitatSpawnSubsystem* Habitat) const;
 FSKCatchResult MakeConfiguredCatch(FName SpeciesId,int32 Seed) const;
};
