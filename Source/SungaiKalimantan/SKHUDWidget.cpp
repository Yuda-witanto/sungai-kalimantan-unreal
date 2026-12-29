#include "SKHUDWidget.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Narrative/SKDialogueQuestComponent.h"

static UTextBlock* MakeLabel(UUserWidget* Owner, UCanvasPanel* Canvas,
	const FString& Text, const FVector2D& Pos, int32 FontSize)
{
	UTextBlock* Label = NewObject<UTextBlock>(Owner);
	Label->SetText(FText::FromString(Text));
	FSlateFontInfo Font = Label->GetFont();
	Font.Size = FontSize;
	Label->SetFont(Font);
	Label->SetColorAndOpacity(FSlateColor(FLinearColor::White));
	Label->SetShadowOffset(FVector2D(1.f, 1.f));
	if (UCanvasPanelSlot* Slot = Canvas->AddChildToCanvas(Label))
	{
		Slot->SetPosition(Pos);
		Slot->SetAutoSize(true);
	}
	return Label;
}

void USKHUDWidget::NativeConstruct()
{
	Super::NativeConstruct();
	UCanvasPanel* Canvas = NewObject<UCanvasPanel>(this);
	WidgetTree->RootWidget = Canvas;

	ClockWeatherText = MakeLabel(this, Canvas, TEXT("06:00 · Cerah"), FVector2D(24.f, 18.f), 22);
	MoneyText = MakeLabel(this, Canvas, TEXT("Rp0"), FVector2D(24.f, 52.f), 22);
	PromptText = MakeLabel(this, Canvas, TEXT(""), FVector2D(24.f, 640.f), 24);
	QuestText = MakeLabel(this, Canvas, TEXT(""), FVector2D(24.f, 126.f), 18);
	RefreshQuestTracker();

	StaminaBar = NewObject<UProgressBar>(this);
	StaminaBar->SetPercent(1.f);
	StaminaBar->SetFillColorAndOpacity(FLinearColor(0.25f, 0.75f, 0.35f));
	if (UCanvasPanelSlot* Slot = Canvas->AddChildToCanvas(StaminaBar))
	{
		Slot->SetPosition(FVector2D(24.f, 92.f));
		Slot->SetSize(FVector2D(260.f, 18.f));
	}
}

void USKHUDWidget::BindQuestTracker(USKDialogueQuestComponent* Quest)
{
	if (QuestComponent) { QuestComponent->OnQuestChanged.RemoveAll(this); }
	QuestComponent = Quest;
	if (QuestComponent) { QuestComponent->OnQuestChanged.AddUObject(this, &USKHUDWidget::RefreshQuestTracker); }
	RefreshQuestTracker();
}

void USKHUDWidget::RefreshQuestTracker()
{
	if (QuestText)
	{
		QuestText->SetText(QuestComponent ? QuestComponent->GetTrackerText() : FText::GetEmpty());
	}
}

void USKHUDWidget::SetClockWeather(const FString& Text)
{
	if (ClockWeatherText) { ClockWeatherText->SetText(FText::FromString(Text)); }
}

void USKHUDWidget::SetMoney(int64 Rupiah)
{
	if (MoneyText)
	{
		MoneyText->SetText(FText::FromString(
			FString::Printf(TEXT("Rp%s"), *FText::AsNumber(Rupiah).ToString())));
	}
}

void USKHUDWidget::SetStamina(float Fraction01)
{
	if (StaminaBar) { StaminaBar->SetPercent(FMath::Clamp(Fraction01, 0.f, 1.f)); }
}

void USKHUDWidget::SetPrompt(const FString& Text)
{
	if (PromptText) { PromptText->SetText(FText::FromString(Text)); }
}
