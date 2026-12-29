#include "Ecology/SKHabitatSpawnSubsystem.h"
#include "Hydro/SKRiverFlowFieldSubsystem.h"
#include "Engine/World.h"

static FSKSpeciesHabitatProfile MakeProfile(FName Id, float Depth, float DepthTol,
	float Flow, float FlowTol, float Canopy, float Peak, float Weight, float RainBonus)
{
	FSKSpeciesHabitatProfile P;
	P.SpeciesId = Id; P.PreferredDepthCm = Depth; P.DepthToleranceCm = DepthTol;
	P.PreferredFlowCmPerSec = Flow; P.FlowToleranceCmPerSec = FlowTol;
	P.PreferredCanopy01 = Canopy; P.PeakHour = Peak; P.BaseWeight = Weight;
	P.RainBonus01 = RainBonus;
	return P;
}

void USKHabitatSpawnSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	if (Profiles.Num() > 0) { return; }
	// Cermin Data/Ecology/fish_habitat.json — ubah di sana, salin ke sini
	// sampai DataTable JSON diimpor di editor.
	Profiles = {
		MakeProfile(TEXT("Toman"),        150.f, 130.f,  8.f, 18.f, 0.8f,  6.f,  6.f, 0.1f),
		MakeProfile(TEXT("Haruan"),       100.f, 110.f,  5.f, 15.f, 0.7f,  6.f, 16.f, 0.2f),
		MakeProfile(TEXT("Baung"),        380.f, 170.f, 25.f, 30.f, 0.4f, 20.f, 24.f, 0.6f),
		MakeProfile(TEXT("Jelawat"),      250.f, 180.f, 55.f, 35.f, 0.3f,  7.f, 22.f, 0.2f),
		MakeProfile(TEXT("Patin"),        320.f, 200.f, 40.f, 40.f, 0.3f, 18.f, 18.f, 0.3f),
		MakeProfile(TEXT("Tapah"),        420.f, 160.f, 20.f, 25.f, 0.5f, 22.f,  2.f, 0.4f),
		MakeProfile(TEXT("Arwana"),       180.f, 120.f, 12.f, 18.f, 0.9f,  6.f,  0.4f, 0.f),
		MakeProfile(TEXT("UdangGalah"),   220.f, 180.f, 18.f, 25.f, 0.6f, 21.f, 20.f, 0.5f),
		MakeProfile(TEXT("KepitingBakau"), 40.f,  70.f,  4.f, 12.f, 0.8f, 19.f, 18.f, 0.3f),
		MakeProfile(TEXT("Seluang"),       80.f,  90.f, 15.f, 25.f, 0.4f,  8.f, 30.f, 0.1f),
	};
}

static float Gaussian(float X, float Mu, float Sigma)
{
	const float D = (X - Mu) / FMath::Max(Sigma, 0.001f);
	return FMath::Exp(-0.5f * D * D);
}

float USKHabitatSpawnSubsystem::Suitability(const FSKSpeciesHabitatProfile& P,
	const FSKHabitatQuery& Q)
{
	float HourDiff = FMath::Abs(Q.TimeOfDayHours - P.PeakHour);
	HourDiff = FMath::Min(HourDiff, 24.f - HourDiff); // melingkar tengah malam
	const float S = Gaussian(Q.DepthCm, P.PreferredDepthCm, P.DepthToleranceCm)
		* Gaussian(Q.FlowCmPerSec, P.PreferredFlowCmPerSec, P.FlowToleranceCmPerSec)
		* Gaussian(Q.CanopyCover01, P.PreferredCanopy01, 0.45f)
		* (0.35f + 0.65f * Gaussian(HourDiff, 0.f, 3.5f))
		* (1.f + P.RainBonus01 * FMath::Clamp(Q.RainIntensity01, 0.f, 1.f));
	return FMath::Clamp(S, 0.f, 2.f);
}

TArray<float> USKHabitatSpawnSubsystem::ComputeWeights(const FSKHabitatQuery& Query) const
{
	TArray<float> Out;
	Out.Reserve(Profiles.Num());
	for (const FSKSpeciesHabitatProfile& P : Profiles)
		Out.Add(P.BaseWeight * Suitability(P, Query));
	return Out;
}

FName USKHabitatSpawnSubsystem::PickSpecies(const FSKHabitatQuery& Query, int32 Seed) const
{
	const TArray<float> Weights = ComputeWeights(Query);
	float Total = 0.f;
	for (float W : Weights) { Total += W; }
	if (Total <= 0.f) { return NAME_None; }
	FRandomStream Rng(Seed);
	float Roll = Rng.FRand() * Total;
	for (int32 i = 0; i < Weights.Num(); ++i)
	{
		Roll -= Weights[i];
		if (Roll <= 0.f) { return Profiles[i].SpeciesId; }
	}
	return Profiles.Last().SpeciesId;
}

FSKHabitatQuery USKHabitatSpawnSubsystem::QueryAt(const FVector& WorldPointCm,
	float TimeOfDayHours, float RainIntensity01, float CanopyCover01) const
{
	FSKHabitatQuery Q;
	Q.TimeOfDayHours = TimeOfDayHours;
	Q.RainIntensity01 = RainIntensity01;
	Q.CanopyCover01 = CanopyCover01;
	if (USKRiverFlowFieldSubsystem* River = GetWorld()
		? GetWorld()->GetSubsystem<USKRiverFlowFieldSubsystem>() : nullptr)
	{
		const FSKRiverSample S = River->SampleRiver(WorldPointCm);
		Q.DepthCm = S.DepthCm;
		Q.FlowCmPerSec = S.FlowVelocityCmPerSec.Size2D();
		Q.DistanceToBankCm = S.DistanceToBankCm;
	}
	return Q;
}
