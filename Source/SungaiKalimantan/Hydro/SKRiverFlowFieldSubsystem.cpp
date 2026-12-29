#include "Hydro/SKRiverFlowFieldSubsystem.h"

TArray<FVector> USKRiverFlowFieldSubsystem::CenterlineCm()
{
	// Sampel world_layout.json (meter, x=timur, z=selatan) -> cm Unreal
	// (X=selatan*100, Y=timur*100, Z=0). Identik SKProceduralWorldBuilder.
	static const float Pts[][2] = {
		{-4.94f,-190.f},{-8.5f,-130.f},{-16.84f,-100.f},{-20.38f,-80.f},
		{-15.99f,-50.f},{-2.48f,-20.f},{5.78f,0.f},{10.02f,20.f},
		{10.28f,40.f},{8.88f,70.f},{12.21f,100.f},{16.09f,120.f},
		{16.78f,150.f},{6.39f,180.f},{1.35f,190.f}
	};
	TArray<FVector> Out;
	for (const auto& P : Pts) { Out.Add(FVector(P[1] * 100.f, P[0] * 100.f, 0.f)); }
	return Out;
}

FSKRiverSample USKRiverFlowFieldSubsystem::SampleRiver(const FVector& WorldPointCm) const
{
	return ComputeSample(WorldPointCm, CenterlineCm(), RiverHalfWidthCm,
		MaxDepthCm, MaxSurfaceFlowCmPerSec);
}

FSKRiverSample USKRiverFlowFieldSubsystem::ComputeSample(const FVector& WorldPointCm,
	const TArray<FVector>& Centerline, float HalfWidthCm,
	float MaxDepthCmIn, float MaxFlowCmPerSec)
{
	FSKRiverSample S;
	if (Centerline.Num() < 2 || HalfWidthCm <= 0.f) { return S; }

	float BestDistSq = TNumericLimits<float>::Max();
	FVector BestClosest = Centerline[0];
	FVector BestDir = FVector::ForwardVector;
	for (int32 i = 0; i + 1 < Centerline.Num(); ++i)
	{
		const FVector Closest = FMath::ClosestPointOnSegment(WorldPointCm, Centerline[i], Centerline[i + 1]);
		const float DistSq = FVector::DistSquared2D(WorldPointCm, Closest);
		if (DistSq < BestDistSq)
		{
			BestDistSq = DistSq;
			BestClosest = Closest;
			BestDir = (Centerline[i + 1] - Centerline[i]).GetSafeNormal2D();
		}
	}

	const float DistToCenterCm = FMath::Sqrt(BestDistSq);
	S.ClosestCenterlinePoint = BestClosest;
	S.DownstreamDirection = BestDir;
	S.DistanceToBankCm = DistToCenterCm - HalfWidthCm;
	S.NormalizedAcross = FMath::Clamp(DistToCenterCm / HalfWidthCm, 0.f, 1.f);
	S.bInRiver = S.DistanceToBankCm <= 0.f;
	if (!S.bInRiver) { return S; }

	const float U = S.NormalizedAcross;
	// Profil parabolik: arus & kedalaman maksimum di thalweg (U=0).
	const float Profile = FMath::Max(0.f, 1.f - U * U);
	S.DepthCm = MaxDepthCmIn * FMath::Pow(Profile, 0.7f);

	// Eddy tepian: komponen melintang kecil yang berbalik tanda secara
	// deterministik sepanjang sungai (cekungan tepian / belakang kayu tumbang).
	const FVector Lateral(-BestDir.Y, BestDir.X, 0.f);
	const float SideSign = FMath::Sign(FVector::DotProduct(WorldPointCm - BestClosest, Lateral));
	const float Eddy = FMath::Sin(BestClosest.X * 0.00035f) * U * U * 0.18f * SideSign;
	S.FlowVelocityCmPerSec = (BestDir * Profile + Lateral * Eddy) * MaxFlowCmPerSec;
	return S;
}
