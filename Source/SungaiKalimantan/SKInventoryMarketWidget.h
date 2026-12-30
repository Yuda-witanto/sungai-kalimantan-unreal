#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "SKInventoryMarketWidget.generated.h"
class UTextBlock; class UButton; class USafeZone; class USKInventoryComponent; class USKMarketComponent; class USKPhotoEncyclopediaAchievementComponent; class USKLocalizationAccessibilityComponent; class USKTutorialComponent;
/** UI UMG C++ inventaris + pasar: daftar tangkapan, nilai quote pasar, tombol Jual Semua. */
UCLASS() class SUNGAIKALIMANTAN_API USKInventoryMarketWidget:public UUserWidget{GENERATED_BODY() public:
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan|UI") void Bind(USKInventoryComponent* InInventory,USKMarketComponent* InMarket,
  USKPhotoEncyclopediaAchievementComponent* InAchievements=nullptr,USKLocalizationAccessibilityComponent* InAccessibility=nullptr,
  USKTutorialComponent* InTutorial=nullptr);
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan|UI") void Refresh();
protected:
 virtual void NativeOnInitialized() override; virtual void NativeConstruct() override;
private:
 UPROPERTY() TObjectPtr<USKInventoryComponent> Inventory;
 UPROPERTY() TObjectPtr<USKMarketComponent> Market;
 UPROPERTY() TObjectPtr<UTextBlock> ListText;
 UPROPERTY() TObjectPtr<UTextBlock> HeaderText;
 UPROPERTY() TObjectPtr<UTextBlock> SellButtonText;
 UPROPERTY() TObjectPtr<UTextBlock> TotalText;
 UPROPERTY() TObjectPtr<UButton> SellButton;
 UPROPERTY() TObjectPtr<USKPhotoEncyclopediaAchievementComponent> Achievements;
 UPROPERTY() TObjectPtr<USKLocalizationAccessibilityComponent> Accessibility;
 UPROPERTY() TObjectPtr<USKTutorialComponent> Tutorial;
 UFUNCTION() void OnSellClicked();
};
