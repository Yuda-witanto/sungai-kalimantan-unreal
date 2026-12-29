#include "System/SKTutorialComponent.h"
#include "System/SKLocalizationAccessibilityComponent.h"
bool USKTutorialComponent::ReportAction(ESKTutorialStep A){
 if(Step==ESKTutorialStep::Done||A!=Step)return false;
 Step=static_cast<ESKTutorialStep>(static_cast<uint8>(Step)+1);return true;}
void USKTutorialComponent::Skip(){Step=ESKTutorialStep::Done;}
float USKTutorialComponent::Progress01()const{
 return (float)static_cast<uint8>(Step)/(float)static_cast<uint8>(ESKTutorialStep::Done);}
FText USKTutorialComponent::Prompt()const{
 const TCHAR* Key=nullptr;
 switch(Step){
 case ESKTutorialStep::Move:Key=TEXT("tutorial_move");break;
 case ESKTutorialStep::LookRiver:Key=TEXT("tutorial_look_river");break;
 case ESKTutorialStep::Cast:Key=TEXT("tutorial_cast");break;
 case ESKTutorialStep::WaitBite:Key=TEXT("tutorial_wait_bite");break;
 case ESKTutorialStep::HookAndReel:Key=TEXT("tutorial_hook_reel");break;
 case ESKTutorialStep::ThrowNet:Key=TEXT("tutorial_throw_net");break;
 case ESKTutorialStep::PlaceBubu:Key=TEXT("tutorial_place_bubu");break;
 case ESKTutorialStep::CollectBubu:Key=TEXT("tutorial_collect_bubu");break;
 case ESKTutorialStep::SellAtMarket:Key=TEXT("tutorial_sell_market");break;
 case ESKTutorialStep::DriveKlotok:Key=TEXT("tutorial_drive_klotok");break;
 default:Key=TEXT("tutorial_done");break;}
 if(const USKLocalizationAccessibilityComponent* Localization=GetOwner()?GetOwner()->FindComponentByClass<USKLocalizationAccessibilityComponent>():nullptr)
  return Localization->Localize(FName(Key));
 return FText::FromString(TEXT("Tutorial selesai. Sungai menunggumu."));
}
