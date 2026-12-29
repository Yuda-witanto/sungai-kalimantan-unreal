#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "SKPlayerCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class USKFishingComponent;
class USKInventoryComponent;
class USKQuestComponent;
class USKCharacterStatsComponent;
class USKSaveGame;
class UInputMappingContext;
class UInputAction;

/** Nelayan pemain: gerak third-person, kamera orbit, alat tangkap, inventaris. */
UCLASS(Blueprintable)
class ASKPlayerCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    ASKPlayerCharacter();
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    virtual void BeginPlay() override;

    UFUNCTION(BlueprintCallable, Category = "SungaiKalimantan|Save")
    bool SaveProgress();

    UFUNCTION(BlueprintCallable, Category = "SungaiKalimantan|Save")
    bool LoadProgress();

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "SungaiKalimantan|Save")
    FString SaveSlotName = TEXT("SungaiKalimantan");

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "SungaiKalimantan|Save")
    int32 SaveUserIndex = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SungaiKalimantan")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SungaiKalimantan")
    TObjectPtr<UCameraComponent> FollowCamera;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SungaiKalimantan")
    TObjectPtr<USKFishingComponent> Fishing;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SungaiKalimantan")
    TObjectPtr<USKInventoryComponent> Inventory;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SungaiKalimantan")
    TObjectPtr<USKQuestComponent> Quests;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SungaiKalimantan")
    TObjectPtr<USKCharacterStatsComponent> CharacterStats;

    // Enhanced Input (diisi di BP_PlayerCharacter)
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    TObjectPtr<UInputMappingContext> MappingContext;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    TObjectPtr<UInputAction> MoveAction;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    TObjectPtr<UInputAction> LookAction;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    TObjectPtr<UInputAction> PrimaryActionInput;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    TObjectPtr<UInputAction> ToolRodAction;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    TObjectPtr<UInputAction> ToolNetAction;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    TObjectPtr<UInputAction> ToolTrapAction;

private:
    void OnMove(const struct FInputActionValue& Value);
    void OnLook(const struct FInputActionValue& Value);
    void OnPrimary();
    void OnToolRod();
    void OnToolNet();
    void OnToolTrap();
};
