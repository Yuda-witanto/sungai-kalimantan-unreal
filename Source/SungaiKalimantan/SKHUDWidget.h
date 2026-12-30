#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "SKHUDWidget.generated.h"

class UTextBlock;
class UProgressBar;
class USafeZone;
class UBorder;
class UCanvasPanel;
class UButton;
class ASKPlayerCharacter;
class ASKDayWeatherManager;
class ASKAudioManager;
class USKDialogueQuestComponent;
class USKLocalizationAccessibilityComponent;

/**
 * HUD C++ (UMG) tanpa aset Blueprint: status dunia, region/minimap,
 * quest tracker, resource, dan prompt dengan safe-zone platform.
 */
UCLASS()
class SUNGAIKALIMANTAN_API USKHUDWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable, Category = "SungaiKalimantan|UI")
	void SetClockWeather(const FString& Text);
	UFUNCTION(BlueprintCallable, Category = "SungaiKalimantan|UI")
	void SetMoney(int64 Rupiah);
	UFUNCTION(BlueprintCallable, Category = "SungaiKalimantan|UI")
	void SetStamina(float Fraction01);
	UFUNCTION(BlueprintCallable, Category = "SungaiKalimantan|UI")
	void SetPrompt(const FString& Text);
	void SetNotification(const FString& Text);
	UFUNCTION(BlueprintCallable,Category="SungaiKalimantan|UI")
	void SetDialogue(const FText& Speaker, const FText& Line);
	void BindQuestTracker(USKDialogueQuestComponent* Quest);

protected:
	virtual void NativeOnInitialized() override; virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:
	UPROPERTY() TObjectPtr<USafeZone> SafeZone;
	UPROPERTY() TObjectPtr<UTextBlock> ClockWeatherText;
	UPROPERTY() TObjectPtr<UTextBlock> RegionText;
	UPROPERTY() TObjectPtr<UTextBlock> MoneyText;
	UPROPERTY() TObjectPtr<UTextBlock> PromptText;
	UPROPERTY() TObjectPtr<UTextBlock> NotificationText;
	UPROPERTY() TObjectPtr<UBorder> DialoguePanel;
	UPROPERTY() TObjectPtr<UTextBlock> DialogueSpeakerText;
	UPROPERTY() TObjectPtr<UTextBlock> DialogueLineText;
	UPROPERTY() TObjectPtr<UButton> DialogueContinueButton;
	UPROPERTY() TObjectPtr<UTextBlock> QuestText;
	UPROPERTY() TObjectPtr<UCanvasPanel> MiniMapCanvas;
	UPROPERTY() TObjectPtr<UTextBlock> PlayerMapMarker;
	UPROPERTY() TArray<TObjectPtr<UTextBlock>> MiniMapMarkerWidgets;
	UPROPERTY() TObjectPtr<UProgressBar> StaminaBar;
	UPROPERTY() TObjectPtr<ASKPlayerCharacter> PlayerCharacter;
	UPROPERTY() TObjectPtr<ASKDayWeatherManager> WeatherManager;
	UPROPERTY() TObjectPtr<ASKAudioManager> AudioManager;
	UPROPERTY() TObjectPtr<USKDialogueQuestComponent> QuestComponent;
	UPROPERTY() TObjectPtr<USKLocalizationAccessibilityComponent> Accessibility;
	FTimerHandle StatusTimer;
	float TextScale = 1.f;
	bool bHighContrast = false;
	void RefreshWorldStatus();
	void RefreshQuestTracker();
	void HandleDialogueLine(FName Speaker,const FText& Line);
	UFUNCTION() void OnDialogueContinueClicked();
};
