#include "SKPlayerCharacter.h"
#include "SKFishingComponent.h"
#include "SKInventoryComponent.h"
#include "SKQuestComponent.h"
#include "SKCharacterStatsComponent.h"
#include "SKSaveGame.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"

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
    Quests = CreateDefaultSubobject<USKQuestComponent>(TEXT("Quests"));
    CharacterStats = CreateDefaultSubobject<USKCharacterStatsComponent>(TEXT("CharacterStats"));
}

void ASKPlayerCharacter::BeginPlay()
{
    Super::BeginPlay();
    if (Inventory && Quests)
    {
        Inventory->OnCatchAdded.AddDynamic(Quests, &USKQuestComponent::HandleCatchAdded);
    }
    if (Inventory && CharacterStats)
    {
        Inventory->OnCatchAdded.AddDynamic(
            CharacterStats, &USKCharacterStatsComponent::GrantCatchExperience);
    }
    LoadProgress();
    if (APlayerController* PC = Cast<APlayerController>(GetController()))
    {
        if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
                ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
        {
            if (MappingContext) { Subsystem->AddMappingContext(MappingContext, 0); }
        }
    }
}

bool ASKPlayerCharacter::SaveProgress()
{
    USKSaveGame* Save = Cast<USKSaveGame>(
        UGameplayStatics::CreateSaveGameObject(USKSaveGame::StaticClass()));
    if (!Save)
    {
        UE_LOG(LogTemp, Error, TEXT("Could not create the Sungai Kalimantan save game."));
        return false;
    }

    Save->PlayerTransform = GetActorTransform();
    Save->bHasPlayerTransform = true;
    if (Inventory)
    {
        Save->Catches = Inventory->Catches;
        Save->MoneyRupiah = Inventory->MoneyRupiah;
    }
    if (Quests)
    {
        Save->TrackedQuests = Quests->TrackedQuests;
        Save->CompletedQuestIds = Quests->CompletedQuestIds;
    }
    if (CharacterStats)
    {
        Save->CharacterStats = CharacterStats->Stats;
    }

    if (!UGameplayStatics::SaveGameToSlot(Save, SaveSlotName, SaveUserIndex))
    {
        UE_LOG(LogTemp, Error, TEXT("Failed to save Sungai Kalimantan progress to slot '%s'."),
            *SaveSlotName);
        return false;
    }
    return true;
}

bool ASKPlayerCharacter::LoadProgress()
{
    if (!UGameplayStatics::DoesSaveGameExist(SaveSlotName, SaveUserIndex))
    {
        return false;
    }

    USKSaveGame* Save = Cast<USKSaveGame>(
        UGameplayStatics::LoadGameFromSlot(SaveSlotName, SaveUserIndex));
    if (!Save)
    {
        UE_LOG(LogTemp, Error, TEXT("Failed to load Sungai Kalimantan save slot '%s'."),
            *SaveSlotName);
        return false;
    }

    if (Save->bHasPlayerTransform)
    {
        SetActorTransform(Save->PlayerTransform);
    }
    if (Inventory)
    {
        Inventory->Catches = Save->Catches;
        Inventory->MoneyRupiah = FMath::Max(0, Save->MoneyRupiah);
    }
    if (Quests)
    {
        Quests->RestoreProgress(Save->TrackedQuests, Save->CompletedQuestIds);
    }
    if (CharacterStats)
    {
        CharacterStats->RestoreStats(Save->CharacterStats);
    }
    return true;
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
    const FRotator YawRotation(0.f, GetControlRotation().Yaw, 0.f);
    AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X), Axis.Y);
    AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y), Axis.X);
}

void ASKPlayerCharacter::OnLook(const FInputActionValue& Value)
{
    const FVector2D Axis = Value.Get<FVector2D>();
    AddControllerYawInput(Axis.X);
    AddControllerPitchInput(Axis.Y);
}

void ASKPlayerCharacter::OnPrimary()  { Fishing->PrimaryAction(); }
void ASKPlayerCharacter::OnToolRod()  { Fishing->SetTool(ESKTool::Pancing); }
void ASKPlayerCharacter::OnToolNet()  { Fishing->SetTool(ESKTool::Jala); }
void ASKPlayerCharacter::OnToolTrap() { Fishing->SetTool(ESKTool::Bubu); }
