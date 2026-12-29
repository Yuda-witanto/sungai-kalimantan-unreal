#pragma once
#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "SKRiverFlowFieldSubsystem.generated.h"

/**
 * Satu sampel medan sungai pada satu titik dunia.
 * Satuan: cm, detik, cm/s (konvensi Unreal). d_bank bertanda:
 * negatif = di dalam alur air, 0 = garis tepian, positif = di darat.
 */
USTRUCT(BlueprintType)
struct FSKRiverSample
{
	GENERATED_BODY()
	/** Kecepatan arus permukaan (cm/s), searah hilir + komponen eddy tepian. */
	UPROPERTY(BlueprintReadOnly) FVector FlowVelocityCmPerSec = FVector::ZeroVector;
	/** Arah hilir ternormalisasi pada titik terdekat di garis tengah. */
	UPROPERTY(BlueprintReadOnly) FVector DownstreamDirection = FVector::ForwardVector;
	/** Titik terdekat pada garis tengah sungai (cm). */
	UPROPERTY(BlueprintReadOnly) FVector ClosestCenterlinePoint = FVector::ZeroVector;
	/** Kedalaman air di titik ini (cm); 0 di darat. */
	UPROPERTY(BlueprintReadOnly) float DepthCm = 0.f;
	/** Jarak bertanda ke tepian d_bank (cm): negatif di air, positif di darat. */
	UPROPERTY(BlueprintReadOnly) float DistanceToBankCm = 0.f;
	/** Posisi melintang ternormalisasi: 0 = thalweg (jalur terdalam), 1 = tepian. */
	UPROPERTY(BlueprintReadOnly) float NormalizedAcross = 1.f;
	UPROPERTY(BlueprintReadOnly) bool bInRiver = false;
};

/**
 * Medan arus sungai spline (ADR-0002). Garis tengah mengikuti
 * Content/Data/world_layout.json; profil arus parabolik terhadap
 * posisi melintang: terkuat di thalweg, melambat + eddy di tepian.
 * Semua konsumen (buoyancy klotok, umpan hanyut, habitat ikan,
 * zonasi PCG) wajib mengambil sampel dari sini, bukan menghitung sendiri.
 */
UCLASS()
class SUNGAIKALIMANTAN_API USKRiverFlowFieldSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()
public:
	/** Setengah lebar alur air (cm). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SungaiKalimantan|Hydro")
	float RiverHalfWidthCm = 1000.f;
	/** Kedalaman maksimum di thalweg (cm). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SungaiKalimantan|Hydro")
	float MaxDepthCm = 450.f;
	/** Kecepatan arus permukaan maksimum di thalweg (cm/s). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SungaiKalimantan|Hydro")
	float MaxSurfaceFlowCmPerSec = 90.f;
	/** Ketinggian permukaan air (cm), digeser pasang-surut oleh manajer cuaca. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SungaiKalimantan|Hydro")
	float WaterSurfaceZCm = 0.f;

	/** Garis tengah sungai (cm), sama dengan SKProceduralWorldBuilder. */
	static TArray<FVector> CenterlineCm();

	UFUNCTION(BlueprintCallable, Category = "SungaiKalimantan|Hydro")
	FSKRiverSample SampleRiver(const FVector& WorldPointCm) const;

	/** Inti murni tanpa state dunia — dipakai unit test deterministik. */
	static FSKRiverSample ComputeSample(const FVector& WorldPointCm,
		const TArray<FVector>& Centerline, float HalfWidthCm,
		float MaxDepthCmIn, float MaxFlowCmPerSec);
};
