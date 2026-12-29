#include "SKBoatPawn.h"
#include "Hydro/SKKlotokBuoyancyComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Components/PointLightComponent.h"
#include "Economy/SKToolShopUpgradeComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "SKCraftingComponent.h"
ASKBoatPawn::ASKBoatPawn(){
 PrimaryActorTick.bCanEverTick=true;
 Hull=CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Hull")); RootComponent=Hull;
 Hull->SetSimulatePhysics(true); Hull->SetMassOverrideInKg(NAME_None,650.f);
 CameraBoom=CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
 CameraBoom->SetupAttachment(RootComponent); CameraBoom->TargetArmLength=1400.f; CameraBoom->bUsePawnControlRotation=true;
 FollowCamera=CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
 FollowCamera->SetupAttachment(CameraBoom,USpringArmComponent::SocketName);
 Buoyancy=CreateDefaultSubobject<USKKlotokBuoyancyComponent>(TEXT("Buoyancy"));
 UpgradeLight=CreateDefaultSubobject<UPointLightComponent>(TEXT("UpgradeLight"));
 UpgradeLight->SetupAttachment(Hull);UpgradeLight->SetRelativeLocation(FVector(80.f,0.f,80.f));UpgradeLight->SetIntensity(0.f);
}
void ASKBoatPawn::Tick(float DeltaSeconds)
{
 Super::Tick(DeltaSeconds);
 if(!FMath::IsFinite(DeltaSeconds)||DeltaSeconds<=0.f)return;
 if(Buoyancy&&FuelLiters>0.f)
  FuelLiters=FMath::Max(0.f,FuelLiters-DeltaSeconds/60.f*0.2f*FMath::Abs(Buoyancy->Throttle)*FuelBurnMultiplier);
 if(Buoyancy&&FuelLiters<=0.f)Buoyancy->Throttle=0.f;
}
void ASKBoatPawn::SetThrottleSteer(float Throttle,float Steer){
 if(Buoyancy){Buoyancy->Throttle=FuelLiters>0.f?FMath::Clamp(Throttle,-1.f,1.f):0.f;Buoyancy->Rudder=FMath::Clamp(Steer,-1.f,1.f);}}

void ASKBoatPawn::ApplyUpgradeEffects(const FSKBoatUpgradeEffects& Effects)
{
 if(!FMath::IsFinite(Effects.Speed)||!FMath::IsFinite(Effects.CurrentResistance)||
    !FMath::IsFinite(Effects.CapacityKg)||!FMath::IsFinite(Effects.Durability)||
    !FMath::IsFinite(Effects.FuelEfficiency))return;
 CargoCapacityKg=25.f+FMath::Max(0.f,Effects.CapacityKg);NetCapacity=FMath::Max(0,Effects.NetCapacity);
 FuelBurnMultiplier=FMath::Clamp(1.f-Effects.FuelEfficiency,0.2f,1.f);
 HullDurabilityBonus=FMath::Clamp(Effects.Durability,0.f,1.f);
 if(Buoyancy)
 {
  Buoyancy->MaxThrustN=2600.f*(1.f+FMath::Clamp(Effects.Speed+Effects.CurrentResistance,0.f,1.f));
  Buoyancy->QuadraticDrag=FMath::Max(50.f,900.f*(1.f-FMath::Clamp(Effects.CurrentResistance,0.f,0.5f)));
 }
 if(UpgradeLight)UpgradeLight->SetIntensity(FMath::Clamp(Effects.Light,0.f,5.f)*1800.f);
 if(Hull)
 {
  if(!UpgradeMaterial)UpgradeMaterial=Hull->CreateAndSetMaterialInstanceDynamic(0);
  if(UpgradeMaterial)
  {
   UpgradeMaterial->SetScalarParameterValue(TEXT("UpgradeDurability"),HullDurabilityBonus);
   UpgradeMaterial->SetScalarParameterValue(TEXT("UpgradeLight"),FMath::Clamp(Effects.Light,0.f,5.f));
   UpgradeMaterial->SetScalarParameterValue(TEXT("HullIntegrity"),HullIntegrity01);
  }
 }
}

void ASKBoatPawn::Refuel(float Liters)
{
 if(FMath::IsFinite(Liters)&&Liters>0.f)FuelLiters=FMath::Clamp(FuelLiters+Liters,0.f,FuelCapacityLiters);
}

void ASKBoatPawn::DamageHull(float Damage01)
{
 if(FMath::IsFinite(Damage01)&&Damage01>0.f)
 {
  HullIntegrity01=FMath::Clamp(HullIntegrity01-Damage01*(1.f-HullDurabilityBonus),0.f,1.f);
  if(UpgradeMaterial)UpgradeMaterial->SetScalarParameterValue(TEXT("HullIntegrity"),HullIntegrity01);
 }
}

bool ASKBoatPawn::RepairHull(USKCraftingComponent* Crafting)
{
 if(!Crafting||HullIntegrity01>=1.f||!Crafting->ConsumeItem(TEXT("kit_perbaikan_perahu"),1))return false;
 HullIntegrity01=FMath::Min(1.f,HullIntegrity01+0.5f);
 if(UpgradeMaterial)UpgradeMaterial->SetScalarParameterValue(TEXT("HullIntegrity"),HullIntegrity01);
 return true;
}
