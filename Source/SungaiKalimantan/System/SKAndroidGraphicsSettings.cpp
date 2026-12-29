#include "System/SKAndroidGraphicsSettings.h"
#include "Camera/CameraComponent.h"
#include "Camera/PlayerCameraManager.h"
#include "GameFramework/PlayerController.h"
#include "HAL/IConsoleManager.h"
#include "System/SKProfilingBudgetComponent.h"
#include "Dom/JsonObject.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"

namespace
{
bool ReadNumber(const TSharedPtr<FJsonObject>& Object, const TCHAR* Key, double Min, double Max, double& Out)
{
	return Object.IsValid() && Object->TryGetNumberField(Key, Out) && FMath::IsFinite(Out) &&
		Out >= Min && Out <= Max;
}

bool ReadBool(const TSharedPtr<FJsonObject>& Object, const TCHAR* Key, bool& Out)
{
	return Object.IsValid() && Object->TryGetBoolField(Key, Out);
}
}

FSKGraphicsProfile USKAndroidGraphicsSettings::ProfileFor(ESKGraphicsPreset P){
 FSKGraphicsProfile R;
 switch(P){
 case ESKGraphicsPreset::Low30:R.ResolutionScale=62.f;R.TargetFPS=30;R.ShadowQuality=0;R.FoliageDensityPercent=35;R.ViewDistanceMeters=240;R.bVolumetricMist=false;break;
 case ESKGraphicsPreset::High60:R.ResolutionScale=100.f;R.TargetFPS=60;R.ShadowQuality=2;R.FoliageDensityPercent=85;R.ViewDistanceMeters=700;R.bVolumetricMist=true;R.bWaterReflections=true;R.CameraFOV=74.f;R.bCameraShake=true;R.RainParticlesPerSecond=300;R.LeafFallPerSecond=5;R.FirefliesPer100m2=10;R.SmokePerSecond=2;break;
 default:R.ResolutionScale=78.f;R.TargetFPS=30;R.ShadowQuality=1;R.FoliageDensityPercent=60;R.ViewDistanceMeters=420;R.bVolumetricMist=true;R.bWaterReflections=true;R.RainParticlesPerSecond=120;R.LeafFallPerSecond=2;R.FirefliesPer100m2=4;R.SmokePerSecond=1;break;}
 return R;}
ESKGraphicsPreset USKAndroidGraphicsSettings::RecommendFor(float Ms,float Temp){
 if(Ms>40.f||Temp>=43.f)return ESKGraphicsPreset::Low30;
 if(Ms<15.f&&Temp<38.f)return ESKGraphicsPreset::High60;
 return ESKGraphicsPreset::Balanced30;}
FSKGraphicsProfile USKAndroidGraphicsSettings::ApplyPreset(ESKGraphicsPreset P){
 Preset=P;bBatterySaver=false;
 const FName ProfileName=P==ESKGraphicsPreset::Low30?TEXT("low30"):
  (P==ESKGraphicsPreset::High60?TEXT("high60"):TEXT("balanced30"));
 const FSKGraphicsProfile* DataProfile=DataProfiles.Find(ProfileName);
 const FSKGraphicsProfile R=DataProfile?*DataProfile:ProfileFor(P);
 auto Set=[](const TCHAR* Name,float V){if(auto*C=IConsoleManager::Get().FindConsoleVariable(Name))C->Set(V,ECVF_SetByGameSetting);};
 Set(TEXT("r.ScreenPercentage"),R.ResolutionScale);
 Set(TEXT("t.MaxFPS"),(float)R.TargetFPS);
 Set(TEXT("sg.ShadowQuality"),(float)R.ShadowQuality);
 Set(TEXT("foliage.DensityScale"),R.FoliageDensityPercent/100.f);
 Set(TEXT("r.ViewDistanceScale"),R.ViewDistanceMeters/500.f);
 Set(TEXT("r.VolumetricFog"),R.bVolumetricMist?1.f:0.f);
 Set(TEXT("r.ReflectionEnvironment"),R.bWaterReflections?1.f:0.f);
 Set(TEXT("r.DefaultFeature.AutoExposure"),1.f);
 if(USKProfilingBudgetComponent* Profiler=GetOwner()?GetOwner()->FindComponentByClass<USKProfilingBudgetComponent>():nullptr)
 {
  Profiler->Budget.DrawCalls=R.DrawCallsBudget;
  Profiler->Budget.TrianglesVisible=R.TrianglesBudget;
  Profiler->Budget.TextureMemoryMB=R.TextureMemoryBudgetMB;
 }
 if(GetWorld())
  if(APlayerController* PC=GetWorld()->GetFirstPlayerController())
  {
   if(PC->PlayerCameraManager)PC->PlayerCameraManager->SetFOV(R.CameraFOV);
   if(APawn* Pawn=PC->GetPawn())
    if(UCameraComponent* Camera=Pawn->FindComponentByClass<UCameraComponent>())
    {
     Camera->PostProcessSettings.bOverride_AutoExposureBias=true;
     Camera->PostProcessSettings.AutoExposureBias=R.ExposureEV;
    }
  }
 return R;}

FSKGraphicsProfile USKAndroidGraphicsSettings::ApplyBatterySaver(bool bEnabled)
{
 FSKGraphicsProfile Result=ApplyPreset(bEnabled?ESKGraphicsPreset::Low30:ESKGraphicsPreset::Balanced30);
 bBatterySaver=bEnabled;
 return Result;
}

bool USKAndroidGraphicsSettings::LoadProfilesJson(const FString& Json)
{
 TSharedPtr<FJsonObject> Root;
 if(!FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Json),Root)||!Root.IsValid())return false;
 const TSharedPtr<FJsonObject>* Profiles=nullptr;
 if(!Root->TryGetObjectField(TEXT("profiles"),Profiles)||!Profiles||!Profiles->IsValid())return false;
 TMap<FName,FSKGraphicsProfile> Parsed;
 const TCHAR* Names[]={TEXT("low30"),TEXT("balanced30"),TEXT("high60")};
 for(const TCHAR* Name:Names)
 {
  const TSharedPtr<FJsonObject>* Entry=nullptr;
  if(!Profiles->Get()->TryGetObjectField(Name,Entry)||!Entry||!Entry->IsValid())return false;
  const TSharedPtr<FJsonObject> Object=*Entry;
  double Resolution=0,Fps=0,Shadow=0,Foliage=0,View=0,Exposure=0,Fov=0;
  bool Mist=false,Reflections=false,Shake=false;
  if(!ReadNumber(Object,TEXT("resolution_scale"),50,100,Resolution)||
     !ReadNumber(Object,TEXT("fps"),15,60,Fps)||!ReadNumber(Object,TEXT("shadow"),0,3,Shadow)||
     !ReadNumber(Object,TEXT("foliage_percent"),0,100,Foliage)||!ReadNumber(Object,TEXT("view_m"),50,1000,View)||
     !ReadNumber(Object,TEXT("exposure_ev"),-4,4,Exposure)||!ReadNumber(Object,TEXT("camera_fov"),60,100,Fov)||
     !ReadBool(Object,TEXT("mist"),Mist)||!ReadBool(Object,TEXT("water_reflections"),Reflections)||
     !ReadBool(Object,TEXT("camera_shake"),Shake))return false;
  FSKGraphicsProfile Profile;
  Profile.ResolutionScale=(float)Resolution;Profile.TargetFPS=FMath::RoundToInt(Fps);
  Profile.ShadowQuality=FMath::RoundToInt(Shadow);Profile.FoliageDensityPercent=FMath::RoundToInt(Foliage);
  Profile.ViewDistanceMeters=FMath::RoundToInt(View);Profile.bVolumetricMist=Mist;
  Profile.bWaterReflections=Reflections;Profile.ExposureEV=(float)Exposure;
  Profile.CameraFOV=(float)Fov;Profile.bCameraShake=Shake;
  double Value=0;
  if(!ReadNumber(Object,TEXT("rain_particles_per_second"),0,1000,Value))return false;Profile.RainParticlesPerSecond=FMath::RoundToInt(Value);
  if(!ReadNumber(Object,TEXT("leaf_fall_per_second"),0,100,Value))return false;Profile.LeafFallPerSecond=FMath::RoundToInt(Value);
  if(!ReadNumber(Object,TEXT("fireflies_per_100m2"),0,100,Value))return false;Profile.FirefliesPer100m2=FMath::RoundToInt(Value);
  if(!ReadNumber(Object,TEXT("smoke_per_second"),0,100,Value))return false;Profile.SmokePerSecond=FMath::RoundToInt(Value);
  const TSharedPtr<FJsonObject>* BudgetObject=nullptr;
  if(!Object->TryGetObjectField(TEXT("budget"),BudgetObject)||!BudgetObject||!BudgetObject->IsValid())return false;
  if(!ReadNumber(*BudgetObject,TEXT("draw_calls"),1,5000,Value))return false;Profile.DrawCallsBudget=FMath::RoundToInt(Value);
  if(!ReadNumber(*BudgetObject,TEXT("triangles_visible"),1,10000000,Value))return false;Profile.TrianglesBudget=FMath::RoundToInt(Value);
  if(!ReadNumber(*BudgetObject,TEXT("texture_memory_mb"),1,8192,Value))return false;Profile.TextureMemoryBudgetMB=FMath::RoundToInt(Value);
  Parsed.Add(FName(Name),Profile);
 }
 DataProfiles=MoveTemp(Parsed);
 return true;
}
