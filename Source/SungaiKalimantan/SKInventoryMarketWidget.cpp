#include "SKInventoryMarketWidget.h"
#include "SKInventoryComponent.h"
#include "SKMarketComponent.h"
#include "Components/Button.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/TextBlock.h"
void USKInventoryMarketWidget::NativeConstruct(){
 Super::NativeConstruct(); UCanvasPanel* Canvas=NewObject<UCanvasPanel>(this); WidgetTree->RootWidget=Canvas;
 auto Label=[this,Canvas](const FString& Text,FVector2D Pos,int32 Size){
  UTextBlock* L=NewObject<UTextBlock>(this); L->SetText(FText::FromString(Text));
  FSlateFontInfo Font=L->GetFont(); Font.Size=Size; L->SetFont(Font);
  if(UCanvasPanelSlot* S=Canvas->AddChildToCanvas(L)){S->SetPosition(Pos);S->SetAutoSize(true);} return L;};
 Label(TEXT("Keranjang & Pasar Pengepul"),FVector2D(32,28),28);
 ListText=Label(TEXT("(kosong)"),FVector2D(32,80),20);
 TotalText=Label(TEXT("Total pasar: Rp0"),FVector2D(32,520),24);
 SellButton=NewObject<UButton>(this);
 UTextBlock* Btn=NewObject<UTextBlock>(this); Btn->SetText(FText::FromString(TEXT("Jual Semua")));
 SellButton->AddChild(Btn); SellButton->OnClicked.AddDynamic(this,&USKInventoryMarketWidget::OnSellClicked);
 if(UCanvasPanelSlot* S=Canvas->AddChildToCanvas(SellButton)){S->SetPosition(FVector2D(32,570));S->SetSize(FVector2D(240,56));}
 Refresh();}
void USKInventoryMarketWidget::Bind(USKInventoryComponent* InInventory,USKMarketComponent* InMarket){
 Inventory=InInventory; Market=InMarket; Refresh();}
void USKInventoryMarketWidget::Refresh(){
 if(!ListText||!TotalText)return;
 if(!Inventory){ListText->SetText(FText::FromString(TEXT("(inventaris belum terhubung)")));return;}
 FString Lines; int32 Total=0;
 for(const FSKCatchResult& C:Inventory->Catches){
  const int32 Quote=Market?Market->QuoteCatch(C):C.ValueRupiah; Total+=Quote;
  Lines+=FString::Printf(TEXT("%s  %.2f kg  Rp%d\n"),*C.DisplayName.ToString(),C.WeightKg,Quote);}
 ListText->SetText(FText::FromString(Lines.IsEmpty()?TEXT("(kosong)"):Lines));
 TotalText->SetText(FText::FromString(FString::Printf(TEXT("Uang Rp%d · Total pasar Rp%d"),Inventory->MoneyRupiah,Total)));}
void USKInventoryMarketWidget::OnSellClicked(){
 if(Inventory)Inventory->SellAllAtMarket(Market); Refresh();}
