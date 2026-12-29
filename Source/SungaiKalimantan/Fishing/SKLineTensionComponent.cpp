#include "Fishing/SKLineTensionComponent.h"

float USKLineTensionComponent::SpringTensionN(float StretchM, float StretchRateMPerSec,
	float K, float Damping)
{
	if (StretchM <= 0.f) { return 0.f; } // senar kendur: tanpa tegangan
	return FMath::Max(0.f, K * StretchM + Damping * StretchRateMPerSec);
}

void USKLineTensionComponent::ResetLine(float NewLengthM)
{
	LineLengthM = FMath::Max(NewLengthM, 0.5f);
	TensionN = 0.f;
	bLineBroken = false;
	PrevStretchM = 0.f;
	BaitVelocityCmPerSec = FVector::ZeroVector;
}

float USKLineTensionComponent::SimulateStep(float DeltaSeconds, const FVector& RodTipCm,
	const FVector& FishCm, float FishPullN, const FVector& FlowCmPerSec)
{
	if (bLineBroken) { TensionN = 0.f; return 0.f; }
	const float Dt = FMath::Clamp(DeltaSeconds, 0.001f, 0.05f);
	const float DistanceM = FVector::Dist(RodTipCm, FishCm) / 100.f;
	const float StretchM = DistanceM - LineLengthM;
	const float StretchRate = (StretchM - PrevStretchM) / Dt;
	PrevStretchM = StretchM;

	// Tarikan ikan menambah regangan efektif: dF/k.
	const float EffectiveStretchM = StretchM + FishPullN / FMath::Max(SpringKNPerM, 1.f);
	TensionN = SpringTensionN(EffectiveStretchM, StretchRate, SpringKNPerM, DampingNPerMPerSec);
	if (TensionN > MaxTensionN) { bLineBroken = true; }

	// Umpan hanyut: relaksasi eksponensial menuju kecepatan arus.
	const float Alpha = 1.f - FMath::Exp(-Dt * 0.8f);
	BaitVelocityCmPerSec = FMath::Lerp(BaitVelocityCmPerSec, FlowCmPerSec, Alpha);
	return TensionN;
}
