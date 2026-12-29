#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SKKlotokBuoyancyComponent.generated.h"

/**
 * Daya apung + propulsi klotok/sampan (ADR-0002).
 * 8 titik probe di lunas; tiap probe memberi gaya apung Archimedes
 * sebanding kedalaman tercelup, ditambah drag hidrodinamik kuadratik
 * terhadap kecepatan relatif air (arus dari USKRiverFlowFieldSubsystem).
 * Satuan SI di dalam rumus (m, kg, N); dikonversi ke cm Unreal saat
 * AddForceAtLocation (gaya Unreal = kg * cm/s^2).
 * Root actor wajib UPrimitiveComponent dengan SimulatePhysics = true.
 */
UCLASS(ClassGroup = (SungaiKalimantan), meta = (BlueprintSpawnableComponent))
class SUNGAIKALIMANTAN_API USKKlotokBuoyancyComponent : public UActorComponent
{
	GENERATED_BODY()
public:
	USKKlotokBuoyancyComponent();

	/** Offset probe lokal (cm): 4 pasang haluan-buritan x kiri-kanan. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SungaiKalimantan|Hydro")
	TArray<FVector> ProbeOffsetsCm;
	/** Volume tercelup maksimum per probe (m^3). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SungaiKalimantan|Hydro")
	float ProbeVolumeM3 = 0.35f;
	/** Kedalaman celup penuh probe (cm). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SungaiKalimantan|Hydro")
	float ProbeSubmergeDepthCm = 45.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SungaiKalimantan|Hydro")
	float WaterDensityKgPerM3 = 1000.f;
	/** Koefisien drag kuadratik lambung (N per (m/s)^2). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SungaiKalimantan|Hydro")
	float QuadraticDrag = 900.f;
	/** Gaya dorong mesin klotok maksimum (N). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SungaiKalimantan|Hydro")
	float MaxThrustN = 2600.f;
	/** Torsi kemudi maksimum (N*m). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SungaiKalimantan|Hydro")
	float MaxRudderTorqueNm = 1400.f;

	/** Input pemain: -1..1. */
	UPROPERTY(BlueprintReadWrite, Category = "SungaiKalimantan|Hydro")
	float Throttle = 0.f;
	UPROPERTY(BlueprintReadWrite, Category = "SungaiKalimantan|Hydro")
	float Rudder = 0.f;
	/** RPM mesin terestimasi untuk audio (0 = mati). */
	UPROPERTY(BlueprintReadOnly, Category = "SungaiKalimantan|Hydro")
	float EngineRpm = 0.f;

	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
		FActorComponentTickFunction* ThisTickFunction) override;

	/** Gaya apung satu probe (N) — murni, untuk unit test. */
	static float ProbeBuoyancyN(float SubmergedDepthCm, float FullDepthCm,
		float VolumeM3, float DensityKgPerM3);
	/** Drag kuadratik bertanda (N) untuk kecepatan relatif (m/s). */
	static float QuadraticDragN(float RelativeSpeedMPerSec, float Coefficient);
};
