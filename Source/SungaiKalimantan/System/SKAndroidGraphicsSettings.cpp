#include "System/SKAndroidGraphicsSettings.h"
#include "HAL/IConsoleManager.h"
FSKGraphicsProfile USKAndroidGraphicsSettings::ProfileFor(ESKGraphicsPreset P){
 FSKGraphicsProfile R;
 switch(P){
 case ESKGraphicsPreset::Low30:R={62.f,30,0,35,240,false};break;
 case ESKGraphicsPreset::High60:R={100.f,60,3,100,700,true};break;
 default:R={78.f,30,1,60,420,true};break;}
 return R;}
ESKGraphicsPreset USKAndroidGraphicsSettings::RecommendFor(float Ms,float Temp){
 if(Ms>40.f||Temp>=43.f)return ESKGraphicsPreset::Low30;
 if(Ms<15.f&&Temp<38.f)return ESKGraphicsPreset::High60;
 return ESKGraphicsPreset::Balanced30;}
FSKGraphicsProfile USKAndroidGraphicsSettings::ApplyPreset(ESKGraphicsPreset P){
 Preset=P;const FSKGraphicsProfile R=ProfileFor(P);
 auto Set=[](const TCHAR* Name,float V){if(auto*C=IConsoleManager::Get().FindConsoleVariable(Name))C->Set(V,ECVF_SetByGameSetting);};
 Set(TEXT("r.ScreenPercentage"),R.ResolutionScale);
 Set(TEXT("t.MaxFPS"),(float)R.TargetFPS);
 Set(TEXT("sg.ShadowQuality"),(float)R.ShadowQuality);
 Set(TEXT("foliage.DensityScale"),R.FoliageDensityPercent/100.f);
 Set(TEXT("r.ViewDistanceScale"),R.ViewDistanceMeters/500.f);
 Set(TEXT("r.VolumetricFog"),R.bVolumetricMist?1.f:0.f);
 return R;}
