#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SKAndroidGraphicsSettings.generated.h"
UENUM(BlueprintType) enum class ESKGraphicsPreset:uint8{Low30,Balanced30,High60,Auto};
USTRUCT(BlueprintType) struct FSKGraphicsProfile{
 GENERATED_BODY()
 UPROPERTY(BlueprintReadWrite) float ResolutionScale=75.f;
 UPROPERTY(BlueprintReadWrite) int32 TargetFPS=30;
 UPROPERTY(BlueprintReadWrite) int32 ShadowQuality=1;
 UPROPERTY(BlueprintReadWrite) int32 FoliageDensityPercent=55;
 UPROPERTY(BlueprintReadWrite) int32 ViewDistanceMeters=350;
 UPROPERTY(BlueprintReadWrite) bool bVolumetricMist=false;
 UPROPERTY(BlueprintReadWrite) bool bWaterReflections=false;
 UPROPERTY(BlueprintReadWrite) float ExposureEV=0.f;
 UPROPERTY(BlueprintReadWrite) float CameraFOV=72.f;
 UPROPERTY(BlueprintReadWrite) bool bCameraShake=false;
 UPROPERTY(BlueprintReadWrite) int32 RainParticlesPerSecond=0;
 UPROPERTY(BlueprintReadWrite) int32 LeafFallPerSecond=0;
 UPROPERTY(BlueprintReadWrite) int32 FirefliesPer100m2=0;
 UPROPERTY(BlueprintReadWrite) int32 SmokePerSecond=0;
 UPROPERTY(BlueprintReadWrite) int32 DrawCallsBudget=650;
 UPROPERTY(BlueprintReadWrite) int32 TrianglesBudget=900000;
 UPROPERTY(BlueprintReadWrite) int32 TextureMemoryBudgetMB=650;
};
/** Preset grafik Android terukur untuk HP menengah (kelas OPPO Reno6):
 *  30 fps stabil lebih penting daripada efek yang membuat panas. */
UCLASS(ClassGroup=(SungaiKalimantan),meta=(BlueprintSpawnableComponent))
class SUNGAIKALIMANTAN_API USKAndroidGraphicsSettings:public UActorComponent{
 GENERATED_BODY() public:
 UPROPERTY(BlueprintReadOnly) ESKGraphicsPreset Preset=ESKGraphicsPreset::Balanced30;
 UPROPERTY(BlueprintReadOnly) bool bBatterySaver=false;
 UFUNCTION(BlueprintPure) static FSKGraphicsProfile ProfileFor(ESKGraphicsPreset P);
 UFUNCTION(BlueprintCallable) FSKGraphicsProfile ApplyPreset(ESKGraphicsPreset P);
 UFUNCTION(BlueprintCallable) FSKGraphicsProfile ApplyBatterySaver(bool bEnabled);
 bool LoadProfilesJson(const FString& Json);
 UFUNCTION(BlueprintPure) static ESKGraphicsPreset RecommendFor(float AvgFrameMs,float BatteryTempC);
private:
 TMap<FName,FSKGraphicsProfile> DataProfiles;
};
