#include "SKHUDWidget.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/Border.h"
#include "Components/Button.h"
#include "Components/ProgressBar.h"
#include "Components/SafeZone.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Narrative/SKDialogueQuestComponent.h"
#include "SKPlayerCharacter.h"
#include "SKDayWeatherManager.h"
#include "SKAudioManager.h"
#include "SKMinimapComponent.h"
#include "World/SKWorldExpansionComponent.h"
#include "System/SKLocalizationAccessibilityComponent.h"
#include "Economy/SKReputationMarketEventComponent.h"
#include "Hydro/SKRiverFlowFieldSubsystem.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "TimerManager.h"

static UTextBlock* MakeLabel(UUserWidget* Owner, UCanvasPanel* Canvas,
	const FString& Text, const FVector2D& Pos, int32 FontSize, float Scale=1.f,
	const FAnchors& Anchors=FAnchors(0.f,0.f,0.f,0.f), const FVector2D& Alignment=FVector2D::ZeroVector,
	bool bHighContrast=false)
{
	UTextBlock* Label = NewObject<UTextBlock>(Owner);
	Label->SetText(FText::FromString(Text));
	FSlateFontInfo Font = Label->GetFont();
	Font.Size = FMath::Clamp(FMath::RoundToInt(FontSize*Scale),12,48);
	Label->SetFont(Font);
	Label->SetColorAndOpacity(FSlateColor(bHighContrast?FLinearColor(1.f,0.9f,0.2f):FLinearColor::White));
	Label->SetShadowOffset(FVector2D(1.f, 1.f));
	if (UCanvasPanelSlot* CanvasSlot = Canvas->AddChildToCanvas(Label))
	{
		CanvasSlot->SetPosition(Pos);
		CanvasSlot->SetAnchors(Anchors);
		CanvasSlot->SetAlignment(Alignment);
		CanvasSlot->SetAutoSize(true);
	}
	return Label;
}

void USKHUDWidget::NativeConstruct() { Super::NativeConstruct(); } void USKHUDWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	SafeZone = NewObject<USafeZone>(this);
	UCanvasPanel* Canvas = NewObject<UCanvasPanel>(this);
	SafeZone->AddChild(Canvas);
	WidgetTree->RootWidget = SafeZone;

	PlayerCharacter = Cast<ASKPlayerCharacter>(GetOwningPlayerPawn());
	if (PlayerCharacter)
	{
		Accessibility = PlayerCharacter->LocalizationAccessibility;
		BindQuestTracker(PlayerCharacter->DialogueQuest);
	}
	for (TActorIterator<ASKDayWeatherManager> It(GetWorld()); It; ++It) { WeatherManager=*It; break; }
	for (TActorIterator<ASKAudioManager> It(GetWorld()); It; ++It) { AudioManager=*It; break; }
	TextScale=Accessibility?FMath::Clamp(Accessibility->TextScale,1.f,1.5f):1.f;
	bHighContrast=Accessibility&&Accessibility->bHighContrast;
	ClockWeatherText = MakeLabel(this, Canvas, TEXT("07:20 · Cerah · Arus 0 cm/s"), FVector2D(20.f, 16.f), 20,TextScale,FAnchors(),FVector2D::ZeroVector,bHighContrast);
	RegionText = MakeLabel(this, Canvas, TEXT("Sungai Utama · Dermaga"), FVector2D(20.f, 48.f), 18,TextScale,FAnchors(),FVector2D::ZeroVector,bHighContrast);
	MoneyText = MakeLabel(this, Canvas, TEXT("Rp0 · Reputasi 0"), FVector2D(20.f, 78.f), 20,TextScale,FAnchors(),FVector2D::ZeroVector,bHighContrast);
	PromptText = MakeLabel(this, Canvas, TEXT(""), FVector2D(0.f, -24.f), 22,TextScale,FAnchors(0.5f,1.f,0.5f,1.f),FVector2D(0.5f,1.f),bHighContrast);
	NotificationText = MakeLabel(this, Canvas, TEXT(""), FVector2D(0.f, 40.f), 20,TextScale,FAnchors(0.5f,0.f,0.5f,0.f),FVector2D(0.5f,0.f),bHighContrast);
	QuestText = MakeLabel(this, Canvas, TEXT(""), FVector2D(20.f, 114.f), 18,TextScale,FAnchors(),FVector2D::ZeroVector,bHighContrast);
	UBorder* MiniMapPanel=NewObject<UBorder>(this);
	MiniMapPanel->SetPadding(FMargin(8.f));
	MiniMapPanel->SetBrushColor(FLinearColor(0.02f,0.04f,0.03f,0.86f));
	MiniMapCanvas=NewObject<UCanvasPanel>(this);
	MiniMapPanel->SetContent(MiniMapCanvas);
	if(UCanvasPanelSlot* CanvasSlot=Canvas->AddChildToCanvas(MiniMapPanel))
	{
		CanvasSlot->SetAnchors(FAnchors(1.f,0.f,1.f,0.f));CanvasSlot->SetAlignment(FVector2D(1.f,0.f));
		CanvasSlot->SetPosition(FVector2D(-20.f,20.f));CanvasSlot->SetSize(FVector2D(190.f,190.f));
	}
	MakeLabel(this,MiniMapCanvas,Accessibility?Accessibility->Localize(TEXT("minimap_title")).ToString():TEXT("Sungai · peta"),
		FVector2D(8.f,4.f),14,TextScale,FAnchors(),FVector2D::ZeroVector,bHighContrast);
	if(PlayerCharacter&&PlayerCharacter->Minimap)
	{
		for(const FSKMinimapMarker& Marker:PlayerCharacter->Minimap->Markers)
		{
			const FVector2D UV=PlayerCharacter->Minimap->WorldToMinimapUV(FVector(Marker.WorldXY.X,Marker.WorldXY.Y,0.f));
			UTextBlock* Dot=MakeLabel(this,MiniMapCanvas,TEXT("•"),FVector2D(12.f+UV.X*160.f,26.f+UV.Y*150.f),13,TextScale);
			MiniMapMarkerWidgets.Add(Dot);
		}
	}
	PlayerMapMarker=MakeLabel(this,MiniMapCanvas,TEXT("▲"),FVector2D(90.f,100.f),16,TextScale,FAnchors(),FVector2D::ZeroVector,true);
	DialoguePanel=NewObject<UBorder>(this);
	DialoguePanel->SetPadding(FMargin(20.f));
	DialoguePanel->SetBrushColor(bHighContrast?FLinearColor(0.02f,0.02f,0.02f,0.98f):FLinearColor(0.02f,0.04f,0.03f,0.88f));
	UVerticalBox* DialogueBox=NewObject<UVerticalBox>(this);
	DialogueSpeakerText=NewObject<UTextBlock>(this);
	DialogueLineText=NewObject<UTextBlock>(this);
	for(UTextBlock* Text:{DialogueSpeakerText,DialogueLineText})
	{
		FSlateFontInfo Font=Text->GetFont();Font.Size=FMath::Clamp(FMath::RoundToInt(20.f*TextScale),16,48);Text->SetFont(Font);
		Text->SetColorAndOpacity(FSlateColor(bHighContrast?FLinearColor(1.f,0.9f,0.2f):FLinearColor::White));
	}
	DialogueBox->AddChildToVerticalBox(DialogueSpeakerText);
	DialogueBox->AddChildToVerticalBox(DialogueLineText);
	DialogueContinueButton=NewObject<UButton>(this);
	UTextBlock* ContinueText=NewObject<UTextBlock>(this);
	ContinueText->SetText(Accessibility?Accessibility->Localize(TEXT("dialog_continue")):FText::FromString(TEXT("Lanjutkan")));
	DialogueContinueButton->AddChild(ContinueText);
	DialogueContinueButton->OnClicked.AddUniqueDynamic(this,&USKHUDWidget::OnDialogueContinueClicked);
	DialogueBox->AddChildToVerticalBox(DialogueContinueButton);
	DialoguePanel->SetContent(DialogueBox);
	DialoguePanel->SetVisibility(ESlateVisibility::Collapsed);
	if(UCanvasPanelSlot* CanvasSlot=Canvas->AddChildToCanvas(DialoguePanel))
	{
		CanvasSlot->SetAnchors(FAnchors(0.5f,0.5f,0.5f,0.5f));CanvasSlot->SetAlignment(FVector2D(0.5f,0.5f));
		CanvasSlot->SetPosition(FVector2D(0.f,100.f));CanvasSlot->SetSize(FVector2D(760.f,180.f));
	}
	RefreshQuestTracker();

	StaminaBar = NewObject<UProgressBar>(this);
	StaminaBar->SetPercent(1.f);
	StaminaBar->SetFillColorAndOpacity(bHighContrast?FLinearColor(1.f,0.85f,0.f):FLinearColor(0.25f, 0.75f, 0.35f));
	if (UCanvasPanelSlot* CanvasSlot = Canvas->AddChildToCanvas(StaminaBar))
	{
		CanvasSlot->SetPosition(FVector2D(20.f, 154.f));
		CanvasSlot->SetSize(FVector2D(250.f, 18.f));
	}
	RefreshWorldStatus();
	GetWorld()->GetTimerManager().SetTimer(StatusTimer,this,&USKHUDWidget::RefreshWorldStatus,
		Accessibility&&Accessibility->bBatterySaver?2.f:1.f,true);
}

void USKHUDWidget::NativeDestruct()
{
	if(GetWorld()) GetWorld()->GetTimerManager().ClearTimer(StatusTimer);
	if(QuestComponent){QuestComponent->OnQuestChanged.RemoveAll(this);QuestComponent->OnDialogueLine.RemoveAll(this);}
	Super::NativeDestruct();
}

void USKHUDWidget::BindQuestTracker(USKDialogueQuestComponent* Quest)
{
	if (QuestComponent) { QuestComponent->OnQuestChanged.RemoveAll(this);QuestComponent->OnDialogueLine.RemoveAll(this); }
	QuestComponent = Quest;
	if (QuestComponent)
	{
		QuestComponent->OnQuestChanged.AddUObject(this, &USKHUDWidget::RefreshQuestTracker);
		QuestComponent->OnDialogueLine.AddUObject(this,&USKHUDWidget::HandleDialogueLine);
	}
	RefreshQuestTracker();
}

void USKHUDWidget::RefreshQuestTracker()
{
	if (QuestText)
	{
		QuestText->SetText(QuestComponent ? QuestComponent->GetTrackerText() : FText::GetEmpty());
	}
}

void USKHUDWidget::RefreshWorldStatus()
{
	if(!PlayerCharacter) PlayerCharacter=Cast<ASKPlayerCharacter>(GetOwningPlayerPawn());
	if(!PlayerCharacter) return;
	float DayMinutes=440.f;
	FName WeatherKey=TEXT("weather_clear");
	if(WeatherManager)
	{
		DayMinutes=WeatherManager->DayMinutes;
		switch(WeatherManager->Weather)
		{
		case ESKWeather::Mendung: WeatherKey=TEXT("weather_cloudy"); break;
		case ESKWeather::Hujan: WeatherKey=TEXT("weather_rain"); break;
		case ESKWeather::HujanLebat: WeatherKey=TEXT("weather_heavy_rain"); break;
		case ESKWeather::Kabut: WeatherKey=TEXT("weather_fog"); break;
		default: WeatherKey=TEXT("weather_clear"); break;
		}
	}
	const int32 Hour=FMath::FloorToInt(DayMinutes/60.f)%24;
	const int32 Minute=FMath::FloorToInt(FMath::Fmod(DayMinutes,60.f));
	const FText TimeText=FText::FromString(FString::Printf(TEXT("%02d:%02d"),Hour,Minute));
	float Flow=0.f;
	if(const USKRiverFlowFieldSubsystem* Field=GetWorld()->GetSubsystem<USKRiverFlowFieldSubsystem>())
		Flow=Field->SampleRiver(PlayerCharacter->GetActorLocation()).FlowVelocityCmPerSec.Size();
	const FText TimeLabel=Accessibility?Accessibility->Localize(TEXT("hud_time")):FText::FromString(TEXT("Waktu"));
	const FText WeatherLabel=Accessibility?Accessibility->Localize(WeatherKey):FText::FromString(TEXT("Cerah"));
	const FText FlowLabel=Accessibility?Accessibility->Localize(TEXT("hud_flow")):FText::FromString(TEXT("Arus"));
	if(ClockWeatherText)
		ClockWeatherText->SetText(FText::Format(FText::FromString(TEXT("{0} {1} · {2} · {3} {4} cm/s")),
			TimeLabel,TimeText,WeatherLabel,FlowLabel,FText::AsNumber(FMath::RoundToInt(Flow))));
	const FName Region=PlayerCharacter->WorldExpansion?PlayerCharacter->WorldExpansion->BranchAt(PlayerCharacter->GetActorLocation()):FName(TEXT("SungaiUtama"));
	if(PlayerCharacter->PhotoEncyclopedia) PlayerCharacter->PhotoEncyclopedia->RecordExploration(Region);
	FText Marker=FText::GetEmpty();
	if(PlayerCharacter->Minimap)
	{
		const FSKMinimapMarker Nearest=PlayerCharacter->Minimap->NearestMarker(PlayerCharacter->GetActorLocation());
		const FVector2D UV=PlayerCharacter->Minimap->WorldToMinimapUV(PlayerCharacter->GetActorLocation());
		const FName MarkerKey(FString::Printf(TEXT("minimap_%s"),*Nearest.Id.ToString()));
		const FText MarkerName=Accessibility&&!Nearest.Id.IsNone()?Accessibility->Localize(MarkerKey):Nearest.Label;
		Marker=FText::Format(FText::FromString(TEXT("{0} {1}% / {2}%")),MarkerName,
			FMath::RoundToInt(UV.X*100.f),FMath::RoundToInt(UV.Y*100.f));
	}
	const float Heading=PlayerCharacter->GetActorRotation().Yaw;
	const TCHAR* Cardinal=FMath::Abs(FMath::FindDeltaAngleDegrees(Heading,0.f))<45.f?TEXT("U"):
		FMath::Abs(FMath::FindDeltaAngleDegrees(Heading,90.f))<45.f?TEXT("T"):
		FMath::Abs(FMath::FindDeltaAngleDegrees(Heading,180.f))<45.f?TEXT("S"):TEXT("B");
	const FText RegionLabel=Accessibility?Accessibility->Localize(TEXT("hud_region")):FText::FromString(TEXT("Wilayah"));
	const FText CompassLabel=Accessibility?Accessibility->Localize(TEXT("hud_compass")):FText::FromString(TEXT("Kompas"));
	if(RegionText) RegionText->SetText(FText::Format(FText::FromString(TEXT("{0}: {1} · {2} · {3} {4}")),
		RegionLabel,FText::FromName(Region),Marker,CompassLabel,FText::FromString(Cardinal)));
	const int32 Reputation=PlayerCharacter->ReputationMarket?PlayerCharacter->ReputationMarket->Reputation.FindRef(TEXT("KampungLanting")):0;
	const FText MoneyLabel=Accessibility?Accessibility->Localize(TEXT("hud_money")):FText::FromString(TEXT("Uang"));
	const FText ReputationLabel=Accessibility?Accessibility->Localize(TEXT("hud_reputation")):FText::FromString(TEXT("Reputasi"));
	if(MoneyText) MoneyText->SetText(FText::Format(FText::FromString(TEXT("{0}: Rp{1} · {2}: {3}")),
		MoneyLabel,FText::AsNumber(PlayerCharacter->Inventory?PlayerCharacter->Inventory->MoneyRupiah:0),ReputationLabel,FText::AsNumber(Reputation)));
	if(PlayerMapMarker&&PlayerCharacter->Minimap)
	{
		const FVector2D UV=PlayerCharacter->Minimap->WorldToMinimapUV(PlayerCharacter->GetActorLocation());
		if(UCanvasPanelSlot* CanvasSlot=Cast<UCanvasPanelSlot>(PlayerMapMarker->Slot))
			CanvasSlot->SetPosition(FVector2D(12.f+UV.X*160.f,26.f+UV.Y*150.f));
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

void USKHUDWidget::SetNotification(const FString& Text)
{
	if(NotificationText) NotificationText->SetText(FText::FromString(Text));
}

void USKHUDWidget::SetDialogue(const FText& Speaker,const FText& Line)
{
	if(!DialoguePanel||!DialogueSpeakerText||!DialogueLineText)return;
	DialogueSpeakerText->SetText(Speaker);DialogueLineText->SetText(Line);
	DialogueLineText->SetAutoWrapText(true);
	DialoguePanel->SetVisibility(Line.IsEmpty()?ESlateVisibility::Collapsed:ESlateVisibility::Visible);
	if(AudioManager)AudioManager->SetDialogActive(!Line.IsEmpty());
}

void USKHUDWidget::HandleDialogueLine(FName Speaker,const FText& Line)
{
	SetDialogue(FText::FromName(Speaker),Line);
}

void USKHUDWidget::OnDialogueContinueClicked()
{
	SetDialogue(FText::GetEmpty(),FText::GetEmpty());
}
