#include "Fishing/SKCastTrajectoryMath.h"

TArray<FVector> USKCastTrajectoryMath::PredictTrajectory(const FVector& OriginCm,
	const FVector& InitialVelocityCmPerSec, float DurationSeconds, int32 Steps, float DragPerSec)
{
	TArray<FVector> Out;
	const int32 N = FMath::Clamp(Steps, 2, 128);
	const float Dt = DurationSeconds / N;
	FVector Pos = OriginCm;
	FVector Vel = InitialVelocityCmPerSec;
	Out.Add(Pos);
	for (int32 i = 0; i < N; ++i)
	{
		Vel.Z -= 981.f * Dt;
		Vel *= FMath::Exp(-DragPerSec * Dt);
		Pos += Vel * Dt;
		Out.Add(Pos);
		if (Pos.Z <= 0.f) { break; } // menyentuh permukaan air
	}
	return Out;
}

FVector USKCastTrajectoryMath::VelocityToReach(const FVector& OriginCm,
	const FVector& TargetCm, float ElevationDegrees)
{
	const FVector Delta = TargetCm - OriginCm;
	const float HorizontalCm = Delta.Size2D();
	const float Elev = FMath::DegreesToRadians(FMath::Clamp(ElevationDegrees, 10.f, 80.f));
	const float CosE = FMath::Cos(Elev);
	// v^2 = g * R^2 / (2 cos^2(e) * (R tan(e) - h))
	const float Denom = 2.f * CosE * CosE * (HorizontalCm * FMath::Tan(Elev) - Delta.Z);
	if (Denom <= 1.f || HorizontalCm <= 1.f) { return FVector::ZeroVector; }
	const float Speed = FMath::Sqrt(981.f * HorizontalCm * HorizontalCm / Denom);
	const FVector Dir2D = FVector(Delta.X, Delta.Y, 0.f).GetSafeNormal();
	return Dir2D * (Speed * CosE) + FVector(0.f, 0.f, Speed * FMath::Sin(Elev));
}
