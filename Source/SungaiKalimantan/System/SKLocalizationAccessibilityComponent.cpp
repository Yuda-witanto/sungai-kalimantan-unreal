#include "SKLocalizationAccessibilityComponent.h"
#include "System/SKRuntimeDataSubsystem.h"
#include "Engine/GameInstance.h"
#include "Dom/JsonObject.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "Misc/ConfigCacheIni.h"
USKLocalizationAccessibilityComponent::USKLocalizationAccessibilityComponent()
{
 PrimaryComponentTick.bCanEverTick=false;
 const TCHAR* Keys[]={TEXT("Fish"),TEXT("Net"),TEXT("Trap"),TEXT("Market"),TEXT("hud_region"),
  TEXT("hud_time"),TEXT("hud_flow"),TEXT("weather_clear"),TEXT("weather_cloudy"),TEXT("weather_rain"),TEXT("weather_heavy_rain"),TEXT("weather_fog"),
  TEXT("hud_money"),TEXT("hud_reputation"),TEXT("hud_compass"),TEXT("market_title"),TEXT("market_sell_all"),
  TEXT("minimap_dermaga"),TEXT("minimap_pasar"),TEXT("minimap_kampung_lanting"),TEXT("minimap_bakau"),TEXT("minimap_rawa"),TEXT("minimap_hulu"),TEXT("minimap_title"),
  TEXT("market_empty"),TEXT("market_total"),TEXT("dialog_continue"),TEXT("quest_ready"),TEXT("quest_progress"),TEXT("quest_available"),TEXT("tutorial_move"),TEXT("tutorial_look_river"),
  TEXT("tutorial_cast"),TEXT("tutorial_wait_bite"),TEXT("tutorial_hook_reel"),TEXT("tutorial_throw_net"),
  TEXT("tutorial_place_bubu"),TEXT("tutorial_collect_bubu"),TEXT("tutorial_sell_market"),
  TEXT("tutorial_drive_klotok"),TEXT("tutorial_done")};
 const TCHAR* Values[]={TEXT("Mancing"),TEXT("Jala"),TEXT("Bubu"),TEXT("Pasar"),TEXT("Wilayah"),
  TEXT("Waktu"),TEXT("Arus"),TEXT("Cerah"),TEXT("Mendung"),TEXT("Hujan"),TEXT("Hujan lebat"),TEXT("Kabut"),
  TEXT("Uang"),TEXT("Reputasi"),TEXT("Kompas"),TEXT("Keranjang & Pasar Pengepul"),TEXT("Jual Semua"),
  TEXT("Dermaga"),TEXT("Pasar Pagi"),TEXT("Kampung Lanting"),TEXT("Hutan Bakau"),TEXT("Rawa"),TEXT("Hulu Sungai"),TEXT("Sungai · peta"),
  TEXT("Keranjang kosong"),TEXT("Uang Rp{0} · Total pasar Rp{1}"),TEXT("Lanjutkan"),TEXT("{0}: siap diklaim"),TEXT("{0}: {1} {2}/{3}"),TEXT("Tersedia: {0}"),
  TEXT("Geser joystick kiri untuk berjalan ke dermaga."),TEXT("Usap layar kanan, hadapkan kamera ke sungai."),
  TEXT("Pilih pancing, tekan tombol aksi untuk melempar umpan."),TEXT("Tunggu umpan hanyut mengikuti arus dan disambar ikan."),
  TEXT("Saat sambar, tekan aksi lalu tahan gulung tanpa memutus senar."),TEXT("Pilih jala dan tebar di air tenang dekat tepian."),
  TEXT("Pilih bubu, pasang dekat lumpur bakau atau lubuk udang."),TEXT("Kembali nanti dan angkat bubu untuk melihat hasil."),
  TEXT("Bawa tangkapan ke pasar pagi dan jual."),TEXT("Naik klotok untuk menyusuri sungai lebih jauh."),
  TEXT("Tutorial selesai. Sungai menunggumu.")};
 for(int32 I=0;I<UE_ARRAY_COUNT(Keys);++I) IdStrings.Add(FName(Keys[I]),Values[I]);
}

void USKLocalizationAccessibilityComponent::BeginPlay()
{
 Super::BeginPlay();
 if(GConfig)
 {
  FString SavedLanguage;GConfig->GetString(TEXT("/Script/SungaiKalimantan.Accessibility"),TEXT("Language"),SavedLanguage,GGameIni);
  if(!SavedLanguage.IsEmpty())Language=SavedLanguage==TEXT("en")?TEXT("en"):TEXT("id");
  GConfig->GetFloat(TEXT("/Script/SungaiKalimantan.Accessibility"),TEXT("TextScale"),TextScale,GGameIni);
  GConfig->GetBool(TEXT("/Script/SungaiKalimantan.Accessibility"),TEXT("bHighContrast"),bHighContrast,GGameIni);
  GConfig->GetBool(TEXT("/Script/SungaiKalimantan.Accessibility"),TEXT("bOneHand"),bOneHand,GGameIni);
  GConfig->GetBool(TEXT("/Script/SungaiKalimantan.Accessibility"),TEXT("bReduceMotion"),bReduceMotion,GGameIni);
  GConfig->GetBool(TEXT("/Script/SungaiKalimantan.Accessibility"),TEXT("bSubtitles"),bSubtitles,GGameIni);
  GConfig->GetBool(TEXT("/Script/SungaiKalimantan.Accessibility"),TEXT("bVibration"),bVibration,GGameIni);
  GConfig->GetBool(TEXT("/Script/SungaiKalimantan.Accessibility"),TEXT("bBatterySaver"),bBatterySaver,GGameIni);
  TextScale=FMath::Clamp(FMath::IsFinite(TextScale)?TextScale:1.f,1.f,1.5f);
 }
 if (UGameInstance* GameInstance=GetWorld()->GetGameInstance())
  if (USKRuntimeDataSubsystem* Data=GameInstance->GetSubsystem<USKRuntimeDataSubsystem>())
  {
   FString Json;
   if (Data->GetDocument(TEXT("localization"),Json)) LoadLocalizationJson(Json);
  }
}

bool USKLocalizationAccessibilityComponent::LoadLocalizationJson(const FString& Json)
{
 TSharedPtr<FJsonObject> Root;
 if(!FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Json),Root)||!Root.IsValid()) return false;
 const TSharedPtr<FJsonObject>* IdObject=nullptr; const TSharedPtr<FJsonObject>* EnObject=nullptr;
 if(!Root->TryGetObjectField(TEXT("id"),IdObject)||!Root->TryGetObjectField(TEXT("en"),EnObject)||
    !IdObject||!EnObject||!IdObject->IsValid()||!EnObject->IsValid()) return false;
 TMap<FName,FString> NewId,NewEn;
 for(const TPair<FString,TSharedPtr<FJsonValue>>& Entry:(*IdObject)->Values)
 {
  FString Value;
  if(Entry.Key.IsEmpty()||!Entry.Value.IsValid()||!Entry.Value->TryGetString(Value)||Value.TrimStartAndEnd().IsEmpty()) return false;
  NewId.Add(FName(Entry.Key),Value);
 }
 for(const TPair<FString,TSharedPtr<FJsonValue>>& Entry:(*EnObject)->Values)
 {
  FString Value;
  if(Entry.Key.IsEmpty()||!Entry.Value.IsValid()||!Entry.Value->TryGetString(Value)||Value.TrimStartAndEnd().IsEmpty()) return false;
  NewEn.Add(FName(Entry.Key),Value);
 }
 if(NewId.Num()==0||NewId.Num()!=NewEn.Num()) return false;
 for(const TPair<FName,FString>& Entry:NewId) if(!NewEn.Contains(Entry.Key)) return false;
 IdStrings=MoveTemp(NewId); EnStrings=MoveTemp(NewEn); return true;
}

FText USKLocalizationAccessibilityComponent::Localize(FName Key) const
{
 const FString* Value=Language==TEXT("en")?EnStrings.Find(Key):nullptr;
 if(!Value) Value=IdStrings.Find(Key);
 return FText::FromString(Value?*Value:Key.ToString());
}

void USKLocalizationAccessibilityComponent::SetLanguage(FName NewLanguage)
{
 Language=NewLanguage==TEXT("en")?TEXT("en"):TEXT("id");
 if(GConfig){GConfig->SetString(TEXT("/Script/SungaiKalimantan.Accessibility"),TEXT("Language"),*Language.ToString(),GGameIni);GConfig->Flush(false,GGameIni);}
}

void USKLocalizationAccessibilityComponent::SetAccessibility(float NewTextScale,bool bNewHighContrast,
 bool bNewReduceMotion,bool bNewSubtitles,bool bNewVibration,bool bNewOneHand,bool bNewBatterySaver)
{
 TextScale=FMath::Clamp(FMath::IsFinite(NewTextScale)?NewTextScale:1.f,1.f,1.5f);
 bHighContrast=bNewHighContrast; bReduceMotion=bNewReduceMotion; bSubtitles=bNewSubtitles;
 bVibration=bNewVibration; bOneHand=bNewOneHand; bBatterySaver=bNewBatterySaver;
 if(GConfig)
 {
  const TCHAR* Section=TEXT("/Script/SungaiKalimantan.Accessibility");
  GConfig->SetFloat(Section,TEXT("TextScale"),TextScale,GGameIni);
  GConfig->SetBool(Section,TEXT("bHighContrast"),bHighContrast,GGameIni);
  GConfig->SetBool(Section,TEXT("bReduceMotion"),bReduceMotion,GGameIni);
  GConfig->SetBool(Section,TEXT("bSubtitles"),bSubtitles,GGameIni);
  GConfig->SetBool(Section,TEXT("bVibration"),bVibration,GGameIni);
  GConfig->SetBool(Section,TEXT("bOneHand"),bOneHand,GGameIni);
  GConfig->SetBool(Section,TEXT("bBatterySaver"),bBatterySaver,GGameIni);
  GConfig->Flush(false,GGameIni);
 }
}

