#include "SKPlayerController.h"
#include "SKPlayerCharacter.h"
#include "SKBoatPawn.h"
#include "System/SKTutorialComponent.h"
#include "Engine/World.h"
#include "EngineUtils.h"
bool ASKPlayerController::ToggleBoat(){
 UWorld* World=GetWorld(); if(!World)return false;
 if(!CharacterPawn) for(TActorIterator<ASKPlayerCharacter> It(World);It;++It){CharacterPawn=*It;break;}
 if(!BoatPawn) for(TActorIterator<ASKBoatPawn> It(World);It;++It){BoatPawn=*It;break;}
 if(!BoatPawn&&CharacterPawn){
  const FVector At=CharacterPawn->GetActorLocation()+CharacterPawn->GetActorForwardVector()*600.f;
  BoatPawn=World->SpawnActor<ASKBoatPawn>(ASKBoatPawn::StaticClass(),FVector(At.X,At.Y,20.f),CharacterPawn->GetActorRotation());}
 if(!CharacterPawn||!BoatPawn)return false;
 RefreshBoatUpgradeEffects();
 if(bOnBoat){Possess(CharacterPawn);CharacterPawn->SetActorLocation(BoatPawn->GetActorLocation()+FVector(0,0,220));bOnBoat=false;}
 else{Possess(BoatPawn);bOnBoat=true;if(CharacterPawn->Tutorial)CharacterPawn->Tutorial->ReportAction(ESKTutorialStep::DriveKlotok);} return true;}

void ASKPlayerController::RefreshBoatUpgradeEffects()
{
 if(CharacterPawn&&BoatPawn&&CharacterPawn->ToolShop)
  BoatPawn->ApplyUpgradeEffects(CharacterPawn->ToolShop->BoatEffects());
}
