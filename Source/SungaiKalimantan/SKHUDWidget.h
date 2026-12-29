#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "SKHUDWidget.generated.h"

class UTextBlock;
class UProgressBar;
class USKDialogueQuestComponent;

/**
 * Tahap 4 — HUD C++ (UMG) tanpa aset Blueprint: jam/cuaca, uang,
 * stamina, dan prompt interaksi. Layout dibangun di NativeConstruct
 * agar langsung tampil di Android; styling final menyusul di editor.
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
	void BindQuestTracker(USKDialogueQuestComponent* Quest);

protected:
	virtual void NativeConstruct() override;

private:
	UPROPERTY() TObjectPtr<UTextBlock> ClockWeatherText;
	UPROPERTY() TObjectPtr<UTextBlock> MoneyText;
	UPROPERTY() TObjectPtr<UTextBlock> PromptText;
	UPROPERTY() TObjectPtr<UTextBlock> QuestText;
	UPROPERTY() TObjectPtr<UProgressBar> StaminaBar;
	UPROPERTY() TObjectPtr<USKDialogueQuestComponent> QuestComponent;
	void RefreshQuestTracker();
};
