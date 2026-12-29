#pragma once
#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "SKCastTrajectoryMath.generated.h"

/** Matematika lemparan pancing/jala: proyektil dengan hambatan udara ringan. */
UCLASS()
class SUNGAIKALIMANTAN_API USKCastTrajectoryMath : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:
	/** Titik lintasan (cm) untuk pratinjau lemparan. Gravitasi 981 cm/s^2. */
	UFUNCTION(BlueprintCallable, Category = "SungaiKalimantan|Fishing")
	static TArray<FVector> PredictTrajectory(const FVector& OriginCm,
		const FVector& InitialVelocityCmPerSec, float DurationSeconds = 2.f,
		int32 Steps = 24, float DragPerSec = 0.12f);

	/** Kecepatan awal (cm/s) untuk mencapai target dengan sudut elevasi tetap. */
	UFUNCTION(BlueprintCallable, Category = "SungaiKalimantan|Fishing")
	static FVector VelocityToReach(const FVector& OriginCm, const FVector& TargetCm,
		float ElevationDegrees = 42.f);
};
