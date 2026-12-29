#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Economy/SKToolShopUpgradeComponent.h"
#include "SKBoatPawn.generated.h"
class UStaticMeshComponent; class USpringArmComponent; class UCameraComponent; class USKKlotokBuoyancyComponent;
class UPointLightComponent;
class UMaterialInstanceDynamic;
class USKCraftingComponent;
/** Perahu klotok playable: mesh placeholder, kamera, buoyancy tahap 6. */
UCLASS(Blueprintable) class SUNGAIKALIMANTAN_API ASKBoatPawn:public APawn{GENERATED_BODY() public:
 ASKBoatPawn();
 virtual void Tick(float DeltaSeconds) override;
 UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="SungaiKalimantan") TObjectPtr<UStaticMeshComponent> Hull;
 UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="SungaiKalimantan") TObjectPtr<USpringArmComponent> CameraBoom;
 UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="SungaiKalimantan") TObjectPtr<UCameraComponent> FollowCamera;
 UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="SungaiKalimantan") TObjectPtr<USKKlotokBuoyancyComponent> Buoyancy;
 UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="SungaiKalimantan") TObjectPtr<UPointLightComponent> UpgradeLight;
 UPROPERTY() TObjectPtr<UMaterialInstanceDynamic> UpgradeMaterial;
 UPROPERTY(BlueprintReadOnly,Category="SungaiKalimantan") float CargoCapacityKg=25.f;
 UPROPERTY(BlueprintReadOnly,Category="SungaiKalimantan") int32 NetCapacity=0;
 UPROPERTY(BlueprintReadOnly,Category="SungaiKalimantan") float FuelBurnMultiplier=1.f;
 UPROPERTY(BlueprintReadOnly,Category="SungaiKalimantan") float HullDurabilityBonus=0.f;
 UPROPERTY(BlueprintReadOnly,Category="SungaiKalimantan") float HullIntegrity01=1.f;
 UPROPERTY(BlueprintReadOnly,Category="SungaiKalimantan") float FuelLiters=40.f;
 UPROPERTY(BlueprintReadOnly,Category="SungaiKalimantan") float FuelCapacityLiters=40.f;
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan") void SetThrottleSteer(float Throttle,float Steer);
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan") void ApplyUpgradeEffects(const FSKBoatUpgradeEffects& Effects);
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan") void Refuel(float Liters);
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan") void DamageHull(float Damage01);
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan") bool RepairHull(USKCraftingComponent* Crafting);
};
