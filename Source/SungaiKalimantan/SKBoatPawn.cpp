#include "SKBoatPawn.h"
#include "Hydro/SKKlotokBuoyancyComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"
ASKBoatPawn::ASKBoatPawn(){
 Hull=CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Hull")); RootComponent=Hull;
 Hull->SetSimulatePhysics(true); Hull->SetMassOverrideInKg(NAME_None,650.f);
 CameraBoom=CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
 CameraBoom->SetupAttachment(RootComponent); CameraBoom->TargetArmLength=1400.f; CameraBoom->bUsePawnControlRotation=true;
 FollowCamera=CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
 FollowCamera->SetupAttachment(CameraBoom,USpringArmComponent::SocketName);
 Buoyancy=CreateDefaultSubobject<USKKlotokBuoyancyComponent>(TEXT("Buoyancy"));}
void ASKBoatPawn::SetThrottleSteer(float Throttle,float Steer){
 if(Buoyancy){Buoyancy->Throttle=FMath::Clamp(Throttle,-1.f,1.f);Buoyancy->Rudder=FMath::Clamp(Steer,-1.f,1.f);}}
