#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "SKTypesStage3.h"
#include "SKNPCCharacter.generated.h"
class ASKDayWeatherManager;

UENUM(BlueprintType) enum class ESKNPCPatrolState:uint8{Idle,Walking,Interacting};
USTRUCT(BlueprintType) struct FSKNPCPatrolWindow{
 GENERATED_BODY()
 UPROPERTY(EditAnywhere,BlueprintReadWrite) float StartHour=0.f;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) float EndHour=24.f;
};

/** NPC desa sungai: jadwal harian, dialog, peran pasar/crafting/quest. */
UCLASS(Blueprintable) class SUNGAIKALIMANTAN_API ASKNPCCharacter:public ACharacter{GENERATED_BODY() public:
 ASKNPCCharacter();
 virtual void BeginPlay() override;
 virtual void Tick(float DeltaSeconds) override;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Patrol") FName DataId;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Patrol") TArray<FVector> PatrolWaypointsCm;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Patrol") TArray<FSKNPCPatrolWindow> PatrolSchedule;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Patrol") float PatrolSpeedCmPerSec=160.f;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Patrol") float PatrolActivationDistanceCm=3000.f;
 UPROPERTY(BlueprintReadOnly,Category="Patrol") ESKNPCPatrolState PatrolState=ESKNPCPatrolState::Idle;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) FSKNPCRow Profile;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) float InteractionRadiusCm=350.f;
 UFUNCTION(BlueprintCallable,Category="Patrol") void BeginInteraction();
 UFUNCTION(BlueprintCallable,Category="Patrol") void EndInteraction();
 UFUNCTION(BlueprintPure,Category="Patrol") static float ComputePatrolSpeedScale(float Rain01,float FlowSpeedCmPerSec);
 bool LoadPatrolProfileJson(const FString& Json,FName NpcId);
 UFUNCTION(BlueprintCallable) FText GreetingForHour(float Hour) const;
 UFUNCTION(BlueprintPure) bool IsMarketOpen(float Hour) const;
private:
 int32 PatrolIndex=0;
};
