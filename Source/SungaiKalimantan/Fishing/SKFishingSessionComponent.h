#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SKTypes.h"
#include "SKFishingSessionComponent.generated.h"
class USKLineTensionComponent; class USKInventoryComponent; class USKMarketComponent;
UENUM(BlueprintType) enum class ESKFishingPhase:uint8{Idle,Casting,Drifting,Bite,Fight,Caught,Escaped};
/** Tahap 7: satu siklus mancing playable cast->drift arus->bite habitat->fight tension->catch->inventory->jual. */
UCLASS(ClassGroup=(SungaiKalimantan),meta=(BlueprintSpawnableComponent))
class SUNGAIKALIMANTAN_API USKFishingSessionComponent:public UActorComponent{GENERATED_BODY() public:
 USKFishingSessionComponent();
 virtual void TickComponent(float DeltaTime,ELevelTick TickType,FActorComponentTickFunction* ThisTickFunction) override;
 UPROPERTY(BlueprintReadOnly,Category="SungaiKalimantan|Fishing") ESKFishingPhase Phase=ESKFishingPhase::Idle;
 UPROPERTY(BlueprintReadOnly,Category="SungaiKalimantan|Fishing") FVector BaitLocationCm=FVector::ZeroVector;
 UPROPERTY(BlueprintReadOnly,Category="SungaiKalimantan|Fishing") FSKCatchResult PendingCatch;
 UPROPERTY(BlueprintReadOnly,Category="SungaiKalimantan|Fishing") float FishDistanceM=0.f;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan|Fishing") float TimeOfDayHours=7.f;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan|Fishing") float RainIntensity01=0.f;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan|Fishing") int32 SessionSeed=20261230;
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan|Fishing") bool BeginCast(const FVector& TargetCm);
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan|Fishing") bool Hook();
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
private:
 float Timer=0.f; float Reel01=0.f; float FishStamina01=1.f; int32 CastCount=0;
 UPROPERTY() TObjectPtr<USKLineTensionComponent> Line;
 void SetPhase(ESKFishingPhase P); USKInventoryComponent* Inventory() const;
};
