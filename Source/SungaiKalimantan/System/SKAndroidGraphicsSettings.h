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
};
/** Preset grafik Android terukur untuk HP menengah (kelas OPPO Reno6):
 *  30 fps stabil lebih penting daripada efek yang membuat panas. */
UCLASS(ClassGroup=(SungaiKalimantan),meta=(BlueprintSpawnableComponent))
class SUNGAIKALIMANTAN_API USKAndroidGraphicsSettings:public UActorComponent{
 GENERATED_BODY() public:
 UPROPERTY(BlueprintReadOnly) ESKGraphicsPreset Preset=ESKGraphicsPreset::Balanced30;
 UFUNCTION(BlueprintPure) static FSKGraphicsProfile ProfileFor(ESKGraphicsPreset P);
 UFUNCTION(BlueprintCallable) FSKGraphicsProfile ApplyPreset(ESKGraphicsPreset P);
 UFUNCTION(BlueprintPure) static ESKGraphicsPreset RecommendFor(float AvgFrameMs,float BatteryTempC);
};
