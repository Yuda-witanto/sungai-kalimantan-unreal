#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SKAnimStateComponent.generated.h"
UENUM(BlueprintType) enum class ESKCharacterAnimState:uint8{Idle,Walk,Run,Swim,Cast,WaitBite,FightFish,ThrowNet,PlaceBubu,RowBoat,DriveKlotok,Talk,Craft,Sleep};
UENUM(BlueprintType) enum class ESKFaunaAnimState:uint8{Idle,Wander,Forage,Flee,Swim,Surface,Dive,Fly,Perch,Call};
/** State animasi code-first untuk AnimBP thin wrapper: parameter blend
 *  deterministik dari kecepatan/aksi, tanpa menebak .uasset. */
UCLASS(ClassGroup=(SungaiKalimantan),meta=(BlueprintSpawnableComponent))
class SUNGAIKALIMANTAN_API USKAnimStateComponent:public UActorComponent{
 GENERATED_BODY() public:
 UPROPERTY(BlueprintReadOnly) ESKCharacterAnimState CharacterState=ESKCharacterAnimState::Idle;
 UPROPERTY(BlueprintReadOnly) ESKFaunaAnimState FaunaState=ESKFaunaAnimState::Idle;
 UPROPERTY(BlueprintReadOnly) float BlendSpeed01=0.f;
 UPROPERTY(BlueprintReadOnly) float LeanDegrees=0.f;
 UFUNCTION(BlueprintCallable) ESKCharacterAnimState UpdateCharacter(float SpeedCmS,bool bSwimming,ESKCharacterAnimState ActionState);
 UFUNCTION(BlueprintCallable) ESKFaunaAnimState UpdateFauna(float SpeedCmS,bool bThreatened,bool bInWater,bool bCanFly,float Hour);
 UFUNCTION(BlueprintPure) static float BlendForSpeed(float SpeedCmS);
};
