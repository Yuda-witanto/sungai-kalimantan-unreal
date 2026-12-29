#include "System/SKTutorialComponent.h"
bool USKTutorialComponent::ReportAction(ESKTutorialStep A){
 if(Step==ESKTutorialStep::Done||A!=Step)return false;
 Step=static_cast<ESKTutorialStep>(static_cast<uint8>(Step)+1);return true;}
void USKTutorialComponent::Skip(){Step=ESKTutorialStep::Done;}
float USKTutorialComponent::Progress01()const{
 return (float)static_cast<uint8>(Step)/(float)static_cast<uint8>(ESKTutorialStep::Done);}
FText USKTutorialComponent::Prompt()const{
 switch(Step){
 case ESKTutorialStep::Move:return FText::FromString(TEXT("Geser joystick kiri untuk berjalan ke dermaga."));
 case ESKTutorialStep::LookRiver:return FText::FromString(TEXT("Usap layar kanan, hadapkan kamera ke sungai."));
 case ESKTutorialStep::Cast:return FText::FromString(TEXT("Pilih pancing, tekan tombol aksi untuk melempar umpan."));
 case ESKTutorialStep::WaitBite:return FText::FromString(TEXT("Tunggu umpan hanyut mengikuti arus dan disambar ikan."));
 case ESKTutorialStep::HookAndReel:return FText::FromString(TEXT("Saat sambar, tekan aksi lalu tahan gulung tanpa memutus senar."));
 case ESKTutorialStep::ThrowNet:return FText::FromString(TEXT("Pilih jala dan tebar di air tenang dekat tepian."));
 case ESKTutorialStep::PlaceBubu:return FText::FromString(TEXT("Pilih bubu, pasang dekat lumpur bakau atau lubuk udang."));
 case ESKTutorialStep::CollectBubu:return FText::FromString(TEXT("Kembali nanti dan angkat bubu untuk melihat hasil."));
 case ESKTutorialStep::SellAtMarket:return FText::FromString(TEXT("Bawa tangkapan ke pasar pagi dan jual."));
 case ESKTutorialStep::DriveKlotok:return FText::FromString(TEXT("Naik klotok untuk menyusuri sungai lebih jauh."));
 default:return FText::FromString(TEXT("Tutorial selesai. Sungai menunggumu."));}}
