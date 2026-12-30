#include "SKInventoryMarketWidget.h"
#include "SKInventoryComponent.h"
#include "SKMarketComponent.h"
#include "Components/Button.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/SafeZone.h"
#include "Components/TextBlock.h"
#include "System/SKPhotoEncyclopediaAchievementComponent.h"
#include "System/SKLocalizationAccessibilityComponent.h"
#include "System/SKTutorialComponent.h"
void USKInventoryMarketWidget::NativeConstruct(){Super::NativeConstruct();Refresh();} void USKInventoryMarketWidget::NativeOnInitialized(){
 Super::NativeOnInitialized(); USafeZone* Safe=NewObject<USafeZone>(this);UCanvasPanel* Canvas=NewObject<UCanvasPanel>(this);Safe->AddChild(Canvas);WidgetTree->RootWidget=Safe;
 auto Label=[this,Canvas](const FString& Text,FVector2D Pos,int32 Size){
  UTextBlock* L=NewObject<UTextBlock>(this); L->SetText(FText::FromString(Text));
  FSlateFontInfo Font=L->GetFont(); Font.Size=Size; L->SetFont(Font);
  if(UCanvasPanelSlot* S=Canvas->AddChildToCanvas(L)){S->SetPosition(Pos);S->SetAutoSize(true);} return L;};
 HeaderText=Label(TEXT("Keranjang & Pasar Pengepul"),FVector2D(32,28),28);
 ListText=Label(TEXT("(kosong)"),FVector2D(32,80),20);
 TotalText=Label(TEXT("Total pasar: Rp0"),FVector2D(32,520),24);
 SellButton=NewObject<UButton>(this);
 SellButtonText=NewObject<UTextBlock>(this); SellButtonText->SetText(FText::FromString(TEXT("Jual Semua")));
 SellButton->AddChild(SellButtonText); SellButton->OnClicked.AddUniqueDynamic(this,&USKInventoryMarketWidget::OnSellClicked);
 if(UCanvasPanelSlot* S=Canvas->AddChildToCanvas(SellButton)){S->SetPosition(FVector2D(32,570));S->SetSize(FVector2D(240,56));}
 Refresh();}
void USKInventoryMarketWidget::Bind(USKInventoryComponent* InInventory,USKMarketComponent* InMarket,
 USKPhotoEncyclopediaAchievementComponent* InAchievements,USKLocalizationAccessibilityComponent* InAccessibility,
 USKTutorialComponent* InTutorial){
 Inventory=InInventory;Market=InMarket;Achievements=InAchievements;Accessibility=InAccessibility;Tutorial=InTutorial;
 if(Accessibility){
  if(HeaderText)HeaderText->SetText(Accessibility->Localize(TEXT("market_title")));
  if(SellButtonText)SellButtonText->SetText(Accessibility->Localize(TEXT("market_sell_all")));
  for(UTextBlock* Text:{HeaderText,ListText,TotalText,SellButtonText})if(Text){FSlateFontInfo Font=Text->GetFont();Font.Size=FMath::Clamp(FMath::RoundToInt(Font.Size*Accessibility->TextScale),12,48);Text->SetFont(Font);}
  if(UCanvasPanelSlot* ButtonCanvasSlot=SellButton?Cast<UCanvasPanelSlot>(SellButton->Slot):nullptr;ButtonCanvasSlot&&Accessibility->bOneHand)
  {ButtonCanvasSlot->SetAnchors(FAnchors(1.f,1.f,1.f,1.f));ButtonCanvasSlot->SetAlignment(FVector2D(1.f,1.f));ButtonCanvasSlot->SetPosition(FVector2D(-24.f,-24.f));ButtonCanvasSlot->SetSize(FVector2D(260.f,64.f));}
  if(Accessibility->bHighContrast&&SellButton)SellButton->SetBackgroundColor(FLinearColor(1.f,0.82f,0.1f));
 }
 Refresh();}
void USKInventoryMarketWidget::Refresh(){
 if(!ListText||!TotalText)return;
 if(!Inventory){ListText->SetText(FText::FromString(TEXT("(inventaris belum terhubung)")));return;}
 FString Lines; int32 Total=0;
 for(const FSKCatchResult& C:Inventory->Catches){
  const int32 Quote=Market?Market->QuoteCatch(C):C.ValueRupiah; Total+=Quote;
  Lines+=FString::Printf(TEXT("%s  %.2f kg  Rp%d\n"),*C.DisplayName.ToString(),C.WeightKg,Quote);}
 ListText->SetText(FText::FromString(Lines.IsEmpty()?(Accessibility?Accessibility->Localize(TEXT("market_empty")).ToString():TEXT("(kosong)")):Lines));
 TotalText->SetText(Accessibility?
  FText::Format(Accessibility->Localize(TEXT("market_total")),FText::AsNumber(Inventory->MoneyRupiah),FText::AsNumber(Total)):
  FText::FromString(FString::Printf(TEXT("Uang Rp%d · Total pasar Rp%d"),Inventory->MoneyRupiah,Total)));}
void USKInventoryMarketWidget::OnSellClicked(){
 if(Inventory){const int32 Sold=Inventory->SellAllAtMarket(Market);if(Sold>0){if(Achievements)Achievements->RecordMarketSale();if(Tutorial)Tutorial->ReportAction(ESKTutorialStep::SellAtMarket);}} Refresh();}
