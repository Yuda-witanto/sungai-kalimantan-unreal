#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "SKTypes.h"
#include "SKPlayerCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class USKFishingComponent;
class USKInventoryComponent;
class USKFishingSessionComponent;
class USKNetComponent;
class USKBubuComponent;
class USKMarketComponent;
class USKSaveManagerComponent;
class USKAnimStateComponent;
class USKDialogueQuestComponent;
class USKStoryWorldComponent;
class USKTutorialComponent;
class USKAndroidGraphicsSettings;
class USKProfilingBudgetComponent;
class USKProceduralMeshFactory;
class USKWorldExpansionComponent; class USKSeasonWeatherComponent; class USKFaunaEcosystemComponent; class USKFishDetailComponent; class USKToolShopUpgradeComponent; class USKReputationMarketEventComponent; class USKPhotoEncyclopediaAchievementComponent; class USKLocalizationAccessibilityComponent; class USKSaveIntegrityComponent;
class USKMinimapComponent;
class USKCraftingComponent;
class USKCharacterStatsComponent;
class USKRiverConservationComponent;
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

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SungaiKalimantan")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SungaiKalimantan")
    TObjectPtr<UCameraComponent> FollowCamera;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SungaiKalimantan")
    TObjectPtr<USKFishingComponent> Fishing;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SungaiKalimantan")
    TObjectPtr<USKInventoryComponent> Inventory;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SungaiKalimantan")
    TObjectPtr<USKFishingSessionComponent> FishingSession;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SungaiKalimantan")
    TObjectPtr<USKNetComponent> Net;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SungaiKalimantan")
    TObjectPtr<USKBubuComponent> Bubu;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SungaiKalimantan")
    TObjectPtr<USKMarketComponent> Market;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SungaiKalimantan")
    TObjectPtr<USKSaveManagerComponent> SaveManager;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SungaiKalimantan")
    TObjectPtr<USKAnimStateComponent> AnimState;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SungaiKalimantan")
    TObjectPtr<USKDialogueQuestComponent> DialogueQuest;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SungaiKalimantan")
    TObjectPtr<USKStoryWorldComponent> StoryWorld;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SungaiKalimantan")
    TObjectPtr<USKTutorialComponent> Tutorial;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SungaiKalimantan")
    TObjectPtr<USKAndroidGraphicsSettings> GraphicsSettings;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SungaiKalimantan")
    TObjectPtr<USKProfilingBudgetComponent> ProfilingBudget;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SungaiKalimantan")
    TObjectPtr<USKProceduralMeshFactory> MeshFactory;

    UPROPERTY(VisibleAnywhere,BlueprintReadOnly) TObjectPtr<USKWorldExpansionComponent> WorldExpansion;
    UPROPERTY(VisibleAnywhere,BlueprintReadOnly) TObjectPtr<USKSeasonWeatherComponent> SeasonWeather;
    UPROPERTY(VisibleAnywhere,BlueprintReadOnly) TObjectPtr<USKFaunaEcosystemComponent> FaunaEcosystem;
    UPROPERTY(VisibleAnywhere,BlueprintReadOnly) TObjectPtr<USKFishDetailComponent> FishDetail;
    UPROPERTY(VisibleAnywhere,BlueprintReadOnly) TObjectPtr<USKToolShopUpgradeComponent> ToolShop;
    UPROPERTY(VisibleAnywhere,BlueprintReadOnly) TObjectPtr<USKReputationMarketEventComponent> ReputationMarket;
    UPROPERTY(VisibleAnywhere,BlueprintReadOnly) TObjectPtr<USKPhotoEncyclopediaAchievementComponent> PhotoEncyclopedia;
    UPROPERTY(VisibleAnywhere,BlueprintReadOnly) TObjectPtr<USKLocalizationAccessibilityComponent> LocalizationAccessibility;
    UPROPERTY(VisibleAnywhere,BlueprintReadOnly) TObjectPtr<USKSaveIntegrityComponent> SaveIntegrity;
    UPROPERTY(VisibleAnywhere,BlueprintReadOnly) TObjectPtr<USKMinimapComponent> Minimap;
    UPROPERTY(VisibleAnywhere,BlueprintReadOnly) TObjectPtr<USKCraftingComponent> Crafting;
    UPROPERTY(VisibleAnywhere,BlueprintReadOnly) TObjectPtr<USKCharacterStatsComponent> CharacterStats;
    UPROPERTY(VisibleAnywhere,BlueprintReadOnly) TObjectPtr<USKRiverConservationComponent> Conservation;
    UFUNCTION(BlueprintCallable,Category="SungaiKalimantan|Needs") bool EatCraftedMeal();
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
    UFUNCTION()
    void OnCatchAdded(const FSKCatchResult& Catch);
    void OnQuestRewardClaimed(FName QuestId);
    void OnMove(const struct FInputActionValue& Value);
    void OnLook(const struct FInputActionValue& Value);
    void OnPrimary();
    void OnToolRod();
    void OnToolNet();
    void OnToolTrap();
};
