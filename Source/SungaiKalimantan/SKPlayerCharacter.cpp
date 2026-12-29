#include "SKPlayerCharacter.h"
#include "SKFishingComponent.h"
#include "SKInventoryComponent.h"
#include "Fishing/SKFishingSessionComponent.h"
#include "SKNetComponent.h"
#include "SKBubuComponent.h"
#include "SKMarketComponent.h"
#include "SKSaveManagerComponent.h"
#include "Animation/SKAnimStateComponent.h"
#include "Narrative/SKDialogueQuestComponent.h"
#include "Narrative/SKStoryWorldComponent.h"
#include "System/SKTutorialComponent.h"
#include "System/SKAndroidGraphicsSettings.h"
#include "System/SKProfilingBudgetComponent.h"
#include "Assets/SKProceduralMeshFactory.h"
#include "World/SKWorldExpansionComponent.h"
#include "World/SKSeasonWeatherComponent.h"
#include "Ecology/SKFaunaEcosystemComponent.h"
#include "Ecology/SKFishDetailComponent.h"
#include "Economy/SKToolShopUpgradeComponent.h"
#include "Economy/SKReputationMarketEventComponent.h"
#include "System/SKPhotoEncyclopediaAchievementComponent.h"
#include "System/SKLocalizationAccessibilityComponent.h"
#include "System/SKSaveIntegrityComponent.h"
#include "System/SKRuntimeDataSubsystem.h"
#include "Hydro/SKRiverFlowFieldSubsystem.h"
#include "SKDayWeatherManager.h"
#include "SKMinimapComponent.h"
#include "SKCraftingComponent.h"
#include "SKCharacterStatsComponent.h"
#include "Ecology/SKRiverConservationComponent.h"
#include "EngineUtils.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Engine/LocalPlayer.h"

ASKPlayerCharacter::ASKPlayerCharacter()
{
    PrimaryActorTick.bCanEverTick = false;
    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = false;
    bUseControllerRotationRoll = false;

    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.f, 540.f, 0.f);
    GetCharacterMovement()->MaxWalkSpeed = 640.f; // cm/detik

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 1050.f;
    CameraBoom->bUsePawnControlRotation = true;
    CameraBoom->SocketOffset = FVector(0.f, 0.f, 170.f);

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;

    Fishing = CreateDefaultSubobject<USKFishingComponent>(TEXT("Fishing"));
    Inventory = CreateDefaultSubobject<USKInventoryComponent>(TEXT("Inventory"));
    FishingSession = CreateDefaultSubobject<USKFishingSessionComponent>(TEXT("FishingSession"));
    Net = CreateDefaultSubobject<USKNetComponent>(TEXT("Net"));
    Bubu = CreateDefaultSubobject<USKBubuComponent>(TEXT("Bubu"));
    Market = CreateDefaultSubobject<USKMarketComponent>(TEXT("Market"));
    SaveManager = CreateDefaultSubobject<USKSaveManagerComponent>(TEXT("SaveManager"));
    AnimState = CreateDefaultSubobject<USKAnimStateComponent>(TEXT("AnimState"));
    DialogueQuest = CreateDefaultSubobject<USKDialogueQuestComponent>(TEXT("DialogueQuest"));
    StoryWorld = CreateDefaultSubobject<USKStoryWorldComponent>(TEXT("StoryWorld"));
    Tutorial = CreateDefaultSubobject<USKTutorialComponent>(TEXT("Tutorial"));
    GraphicsSettings = CreateDefaultSubobject<USKAndroidGraphicsSettings>(TEXT("GraphicsSettings"));
    ProfilingBudget = CreateDefaultSubobject<USKProfilingBudgetComponent>(TEXT("ProfilingBudget"));
    MeshFactory = CreateDefaultSubobject<USKProceduralMeshFactory>(TEXT("MeshFactory"));
    WorldExpansion = CreateDefaultSubobject<USKWorldExpansionComponent>(TEXT("WorldExpansion"));
    SeasonWeather = CreateDefaultSubobject<USKSeasonWeatherComponent>(TEXT("SeasonWeather"));
    FaunaEcosystem = CreateDefaultSubobject<USKFaunaEcosystemComponent>(TEXT("FaunaEcosystem"));
    FishDetail = CreateDefaultSubobject<USKFishDetailComponent>(TEXT("FishDetail"));
    ToolShop = CreateDefaultSubobject<USKToolShopUpgradeComponent>(TEXT("ToolShop"));
    ReputationMarket = CreateDefaultSubobject<USKReputationMarketEventComponent>(TEXT("ReputationMarket"));
    PhotoEncyclopedia = CreateDefaultSubobject<USKPhotoEncyclopediaAchievementComponent>(TEXT("PhotoEncyclopedia"));
    LocalizationAccessibility = CreateDefaultSubobject<USKLocalizationAccessibilityComponent>(TEXT("LocalizationAccessibility"));
    SaveIntegrity = CreateDefaultSubobject<USKSaveIntegrityComponent>(TEXT("SaveIntegrity"));
    Minimap = CreateDefaultSubobject<USKMinimapComponent>(TEXT("Minimap"));
    Crafting = CreateDefaultSubobject<USKCraftingComponent>(TEXT("Crafting"));
    CharacterStats = CreateDefaultSubobject<USKCharacterStatsComponent>(TEXT("CharacterStats"));
    Conservation = CreateDefaultSubobject<USKRiverConservationComponent>(TEXT("Conservation"));
}

void ASKPlayerCharacter::BeginPlay()
{
    Super::BeginPlay();
    if (GraphicsSettings)
    {
        if (UGameInstance* GameInstance = GetGameInstance())
        {
            if (const USKRuntimeDataSubsystem* RuntimeData =
                    GameInstance->GetSubsystem<USKRuntimeDataSubsystem>())
            {
                FString VisualProfiles;
                if (RuntimeData->GetDocument(TEXT("visuals"), VisualProfiles))
                {
                    if (!GraphicsSettings->LoadProfilesJson(VisualProfiles))
                    {
                        UE_LOG(LogTemp, Warning, TEXT("SK visual profiles invalid; using C++ defaults"));
                    }
                    if(UGameInstance* GameInstance=GetGameInstance())
                    {
                        if(const USKRuntimeDataSubsystem* RuntimeData=GameInstance->GetSubsystem<USKRuntimeDataSubsystem>())
                        {
                            FString Json;
                            if(Crafting&&RuntimeData->GetDocument(TEXT("crafting"),Json)&&!Crafting->LoadRecipesJson(Json))
                                UE_LOG(LogTemp,Warning,TEXT("SK crafting recipes invalid; crafting stays unavailable"));
                            if(ToolShop&&RuntimeData->GetDocument(TEXT("upgrades"),Json)&&!ToolShop->LoadUpgradeDataJson(Json))
                                UE_LOG(LogTemp,Warning,TEXT("SK boat upgrades invalid; C++ defaults remain active"));
                            if(CharacterStats&&RuntimeData->GetDocument(TEXT("needs"),Json)&&!CharacterStats->LoadNeedsJson(Json))
                                UE_LOG(LogTemp,Warning,TEXT("SK player needs invalid; C++ defaults remain active"));
                        }
                    }
                }
            }
        }
        GraphicsSettings->ApplyPreset(GraphicsSettings->Preset);
    }
    if (Inventory && DialogueQuest)
    {
        Inventory->OnCatchAdded.AddUniqueDynamic(this, &ASKPlayerCharacter::OnCatchAdded);
        DialogueQuest->OnQuestRewardClaimed.AddUObject(this,&ASKPlayerCharacter::OnQuestRewardClaimed);
    }
    if (APlayerController* PC = Cast<APlayerController>(GetController()))
    {
        if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
                ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
        {
            if (MappingContext) { Subsystem->AddMappingContext(MappingContext, 0); }
        }
    }
}

void ASKPlayerCharacter::OnQuestRewardClaimed(FName)
{
    if(PhotoEncyclopedia) PhotoEncyclopedia->RecordQuestCompleted();
    if(StoryWorld) StoryWorld->RecordQuestCompleted();
}

bool ASKPlayerCharacter::EatCraftedMeal()
{
    if(!CharacterStats||!Crafting||Crafting->ItemCount(TEXT("bekal_nelayan"))<=0||
       !CharacterStats->bNeedsEnabled||
       (CharacterStats->Stats.Hunger>=100.f&&CharacterStats->Stats.Stamina>=100.f))return false;
    return Crafting->ConsumeItem(TEXT("bekal_nelayan"),1)&&CharacterStats->EatMeal();
}

void ASKPlayerCharacter::OnCatchAdded(const FSKCatchResult& Catch)
{
    float FlowSpeed = 0.f;
    if (const USKRiverFlowFieldSubsystem* Flow = GetWorld()->GetSubsystem<USKRiverFlowFieldSubsystem>())
    {
        FlowSpeed = Flow->SampleRiver(GetActorLocation()).FlowVelocityCmPerSec.Size();
    }
    float Rain01 = SeasonWeather ? SeasonWeather->Rain01 : 0.f;
    for (TActorIterator<ASKDayWeatherManager> It(GetWorld()); It; ++It)
    {
        Rain01 = It->Weather == ESKWeather::Hujan ? 0.7f : (It->Weather == ESKWeather::HujanLebat ? 1.f : 0.f);
        break;
    }
    if (Market) { Market->SetEnvironmentalConditions(Rain01, FlowSpeed); }
    if (DialogueQuest)
    {
        DialogueQuest->SetEnvironmentalConditions(Rain01, FlowSpeed);
        DialogueQuest->RecordCatch(Catch.SpeciesId);
    }
    if (PhotoEncyclopedia) { PhotoEncyclopedia->RecordSpeciesCatch(Catch.SpeciesId); }
}

void ASKPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        if (MoveAction)  { EIC->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ASKPlayerCharacter::OnMove); }
        if (LookAction)  { EIC->BindAction(LookAction, ETriggerEvent::Triggered, this, &ASKPlayerCharacter::OnLook); }
        if (PrimaryActionInput) { EIC->BindAction(PrimaryActionInput, ETriggerEvent::Started, this, &ASKPlayerCharacter::OnPrimary); }
        if (ToolRodAction)  { EIC->BindAction(ToolRodAction, ETriggerEvent::Started, this, &ASKPlayerCharacter::OnToolRod); }
        if (ToolNetAction)  { EIC->BindAction(ToolNetAction, ETriggerEvent::Started, this, &ASKPlayerCharacter::OnToolNet); }
        if (ToolTrapAction) { EIC->BindAction(ToolTrapAction, ETriggerEvent::Started, this, &ASKPlayerCharacter::OnToolTrap); }
    }
}

void ASKPlayerCharacter::OnMove(const FInputActionValue& Value)
{
    const FVector2D Axis = Value.Get<FVector2D>();
    if(!Axis.IsNearlyZero()&&Tutorial)Tutorial->ReportAction(ESKTutorialStep::Move);
    const FRotator YawRotation(0.f, GetControlRotation().Yaw, 0.f);
    AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X), Axis.Y);
    AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y), Axis.X);
}

void ASKPlayerCharacter::OnLook(const FInputActionValue& Value)
{
    const FVector2D Axis = Value.Get<FVector2D>();
    if(!Axis.IsNearlyZero()&&Tutorial)Tutorial->ReportAction(ESKTutorialStep::LookRiver);
    AddControllerYawInput(Axis.X);
    AddControllerPitchInput(Axis.Y);
}

void ASKPlayerCharacter::OnPrimary()
{
    FVector Forward = GetActorForwardVector(); Forward.Z = 0.f; Forward.Normalize();
    const FVector Target = GetActorLocation() + Forward * 700.f;
    switch (Fishing->CurrentTool)
    {
    case ESKTool::Pancing:
        if (FishingSession->Phase == ESKFishingPhase::Bite)
        {
            if(Tutorial)Tutorial->ReportAction(ESKTutorialStep::WaitBite);
            if(FishingSession->HookAtTiming(FishingSession->HookTiming01())&&Tutorial)Tutorial->ReportAction(ESKTutorialStep::HookAndReel);
        }
        else if (FishingSession->Phase == ESKFishingPhase::Fight)
        { FishingSession->SetReelInput(1.f);if(Tutorial)Tutorial->ReportAction(ESKTutorialStep::HookAndReel); }
        else { FishingSession->BeginCast(Target); Tutorial->ReportAction(ESKTutorialStep::Cast); }
        break;
    case ESKTool::Jala:
        Net->BonusCatchCapacity=ToolShop?ToolShop->BoatEffects().NetCapacity:0;
        Net->ThrowNetAt(Target, Inventory, 20261230);
        Tutorial->ReportAction(ESKTutorialStep::ThrowNet);
        break;
    case ESKTool::Bubu:
        {
        const TArray<FSKCatchResult> Collected=Bubu->CollectNearest(GetActorLocation(), Inventory, 20261230);
        if(Collected.Num()>0)
        {
            if(PhotoEncyclopedia)PhotoEncyclopedia->RecordBubuCatch(Collected.Num());
            if(Tutorial)Tutorial->ReportAction(ESKTutorialStep::CollectBubu);
        }
        if (Collected.Num() == 0)
        { if(Bubu->PlaceBubuAt(Target)&&Tutorial)Tutorial->ReportAction(ESKTutorialStep::PlaceBubu); }
        }
        break;
    }
}
void ASKPlayerCharacter::OnToolRod()  { Fishing->SetTool(ESKTool::Pancing); }
void ASKPlayerCharacter::OnToolNet()  { Fishing->SetTool(ESKTool::Jala); }
void ASKPlayerCharacter::OnToolTrap() { Fishing->SetTool(ESKTool::Bubu); }
