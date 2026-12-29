#include "SKSaveManagerComponent.h"
#include "SKSaveGame.h"
#include "SKInventoryComponent.h"
#include "SKFishingComponent.h"
#include "SKBubuComponent.h"
#include "Kismet/GameplayStatics.h"
bool USKSaveManagerComponent::SaveNow(float DayMinutes){
 AActor* Owner=GetOwner(); if(!Owner)return false;
 USKSaveGame* Save=Cast<USKSaveGame>(UGameplayStatics::CreateSaveGameObject(USKSaveGame::StaticClass()));
 if(!Save)return false;
 if(USKInventoryComponent* Inv=Owner->FindComponentByClass<USKInventoryComponent>()){
  Save->MoneyRupiah=Inv->MoneyRupiah; Save->Catches=Inv->Catches;}
 if(USKFishingComponent* Fish=Owner->FindComponentByClass<USKFishingComponent>()) Save->CurrentTool=Fish->CurrentTool;
 if(USKBubuComponent* Bubu=Owner->FindComponentByClass<USKBubuComponent>())
  for(const FSKPlacedBubu& B:Bubu->Placed) Save->BubuLocationsCm.Add(B.LocationCm);
 Save->PlayerLocationCm=Owner->GetActorLocation(); Save->DayMinutes=DayMinutes; Save->SaveVersion=7;
 return UGameplayStatics::SaveGameToSlot(Save,SlotName,0);}
bool USKSaveManagerComponent::LoadNow(float& OutDayMinutes){
 AActor* Owner=GetOwner(); if(!Owner||!UGameplayStatics::DoesSaveGameExist(SlotName,0))return false;
 USKSaveGame* Save=Cast<USKSaveGame>(UGameplayStatics::LoadGameFromSlot(SlotName,0));
 if(!Save||!IsValidSaveVersion(Save->SaveVersion))return false;
 if(USKInventoryComponent* Inv=Owner->FindComponentByClass<USKInventoryComponent>())
  Inv->RestoreState(Save->Catches,Save->MoneyRupiah);
 if(USKFishingComponent* Fish=Owner->FindComponentByClass<USKFishingComponent>()) Fish->SetTool(Save->CurrentTool);
 if(USKBubuComponent* Bubu=Owner->FindComponentByClass<USKBubuComponent>()){
  Bubu->Placed.Empty(); for(const FVector& Loc:Save->BubuLocationsCm) Bubu->PlaceBubuAt(Loc);}
 Owner->SetActorLocation(Save->PlayerLocationCm); OutDayMinutes=Save->DayMinutes; return true;}
