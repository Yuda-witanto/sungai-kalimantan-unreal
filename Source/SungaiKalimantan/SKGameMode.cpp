#include "SKGameMode.h"
#include "SKPlayerCharacter.h"
#include "SKProceduralWorldBuilder.h"
#include "SKHUDWidget.h"
#include "SKPlayerController.h"
#include "SKInventoryMarketWidget.h"
#include "SKInventoryComponent.h"
#include "SKMarketComponent.h"
#include "Narrative/SKDialogueQuestComponent.h"
#include "SKDayWeatherManager.h"
#include "SKAudioManager.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Blueprint/UserWidget.h"

ASKGameMode::ASKGameMode()
{
    DefaultPawnClass = ASKPlayerCharacter::StaticClass();
    PlayerControllerClass = ASKPlayerController::StaticClass();
}

void ASKGameMode::BeginPlay()
{
    Super::BeginPlay();
    // Tahap 4: dunia prosedural + HUD C++ langsung tampil tanpa aset editor.
    if (UWorld* World = GetWorld())
    {
        World->SpawnActor<ASKProceduralWorldBuilder>(
            ASKProceduralWorldBuilder::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator);
        bool bHasWeatherManager = false;
        for (TActorIterator<ASKDayWeatherManager> It(World); It; ++It)
        {
            bHasWeatherManager = true;
            break;
        }
        if (!bHasWeatherManager)
        {
            World->SpawnActor<ASKDayWeatherManager>(
                ASKDayWeatherManager::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator);
        }
        bool bHasAudioManager=false;
        for(TActorIterator<ASKAudioManager> It(World);It;++It){bHasAudioManager=true;break;}
        if(!bHasAudioManager)
        {
            ASKAudioManager* Audio=World->SpawnActor<ASKAudioManager>(
                ASKAudioManager::StaticClass(),FVector::ZeroVector,FRotator::ZeroRotator);
            if(Audio) Audio->ActivateSystem();
        }
    }
    if (APlayerController* PC = GetWorld() ? GetWorld()->GetFirstPlayerController() : nullptr)
    {
        if (USKHUDWidget* HUD = CreateWidget<USKHUDWidget>(PC, USKHUDWidget::StaticClass()))
        {
            HUD->AddToViewport();
            HUD->SetPrompt(TEXT("Hadap ke sungai untuk mancing / menjala / memasang bubu"));
            if (ASKPlayerCharacter* Player = Cast<ASKPlayerCharacter>(PC->GetPawn()))
            { HUD->BindQuestTracker(Player->DialogueQuest); }
        }
        if (USKInventoryMarketWidget* Panel = CreateWidget<USKInventoryMarketWidget>(PC, USKInventoryMarketWidget::StaticClass()))
        {
            if (ASKPlayerCharacter* Player = Cast<ASKPlayerCharacter>(PC->GetPawn()))
            { Panel->Bind(Player->Inventory, Player->Market,Player->PhotoEncyclopedia,Player->LocalizationAccessibility,Player->Tutorial); }
            Panel->AddToViewport(1);
        }
    }
}
