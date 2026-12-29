#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SKBioacousticParameterDriver.generated.h"

/** Gain tiap layer MetaSounds (0..1), hasil ComputeMix. */
USTRUCT(BlueprintType)
struct FSKBioacousticMix
{
	GENERATED_BODY()
	UPROPERTY(BlueprintReadOnly) float Cicada = 0.f;       // tonggeret siang
	UPROPERTY(BlueprintReadOnly) float Hornbill = 0.f;     // enggang pagi/sore
	UPROPERTY(BlueprintReadOnly) float Frog = 0.f;         // katak senja-malam
	UPROPERTY(BlueprintReadOnly) float Cricket = 0.f;      // jangkrik malam
	UPROPERTY(BlueprintReadOnly) float RiverFlow = 0.f;    // desiran arus
	UPROPERTY(BlueprintReadOnly) float RainCanopy = 0.f;   // hujan di kanopi
	UPROPERTY(BlueprintReadOnly) float RainWater = 0.f;    // hujan di permukaan air
	UPROPERTY(BlueprintReadOnly) float RainRoof = 0.f;     // hujan di atap kayu
	UPROPERTY(BlueprintReadOnly) float KlotokEngine = 0.f; // mesin + kavitasi
};

/**
 * Bioakustik prosedural (ADR-0004): parameter runtime (jam, hujan,
 * kecepatan/RPM perahu, d_bank) -> gain layer MetaSounds.
 * Siklus diurnal cermin Data/Ecology/audio_diurnal.json.
 */
UCLASS(ClassGroup = (SungaiKalimantan), meta = (BlueprintSpawnableComponent))
class SUNGAIKALIMANTAN_API USKBioacousticParameterDriver : public UActorComponent
{
	GENERATED_BODY()
public:
	UPROPERTY(BlueprintReadOnly, Category = "SungaiKalimantan|Audio")
	FSKBioacousticMix CurrentMix;

	UFUNCTION(BlueprintCallable, Category = "SungaiKalimantan|Audio")
	FSKBioacousticMix UpdateMix(float TimeOfDayHours, float RainIntensity01,
		float BoatSpeedCmPerSec, float EngineRpm, float DistanceToBankCm);

	/** Inti murni — untuk unit test. */
	static FSKBioacousticMix ComputeMix(float TimeOfDayHours, float RainIntensity01,
		float BoatSpeedCmPerSec, float EngineRpm, float DistanceToBankCm);
};
