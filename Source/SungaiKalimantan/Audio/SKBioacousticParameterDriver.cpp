#include "Audio/SKBioacousticParameterDriver.h"

static float SmoothBand(float X, float RiseStart, float RiseEnd, float FallStart, float FallEnd)
{
	// Trapesium halus 0..1 untuk jendela jam aktivitas.
	const float Rise = FMath::SmoothStep(RiseStart, RiseEnd, X);
	const float Fall = 1.f - FMath::SmoothStep(FallStart, FallEnd, X);
	return FMath::Clamp(FMath::Min(Rise, Fall), 0.f, 1.f);
}

FSKBioacousticMix USKBioacousticParameterDriver::ComputeMix(float TimeOfDayHours,
	float RainIntensity01, float BoatSpeedCmPerSec, float EngineRpm, float DistanceToBankCm)
{
	const float H = FMath::Fmod(TimeOfDayHours + 24.f, 24.f);
	const float Rain = FMath::Clamp(RainIntensity01, 0.f, 1.f);
	FSKBioacousticMix M;
	M.Cicada = SmoothBand(H, 7.f, 9.f, 16.f, 18.5f) * (1.f - 0.7f * Rain);
	// Enggang: dua puncak, pagi dan sore.
	M.Hornbill = FMath::Max(SmoothBand(H, 5.5f, 6.5f, 8.5f, 10.f),
		SmoothBand(H, 15.5f, 16.5f, 17.5f, 18.5f)) * (1.f - 0.8f * Rain);
	// Katak & jangkrik: senja sampai fajar (melintasi tengah malam).
	const float Night = FMath::Max(SmoothBand(H, 17.5f, 19.f, 23.9f, 24.f),
		SmoothBand(H, 0.f, 0.1f, 4.5f, 6.f));
	M.Frog = Night * (0.55f + 0.45f * Rain);
	M.Cricket = Night * (1.f - 0.6f * Rain);
	// Arus lebih terdengar dekat tepian/arus sempit.
	M.RiverFlow = FMath::Clamp(0.35f + 0.4f * FMath::Exp(-FMath::Abs(DistanceToBankCm) / 600.f)
		+ BoatSpeedCmPerSec / 900.f, 0.f, 1.f);
	// Hujan: kanopi dominan di dekat tepian, air dominan di tengah sungai.
	const float NearBank = FMath::Exp(-FMath::Abs(DistanceToBankCm) / 900.f);
	M.RainCanopy = Rain * (0.35f + 0.65f * NearBank);
	M.RainWater = Rain * (1.f - 0.55f * NearBank);
	M.RainRoof = Rain * 0.8f;
	M.KlotokEngine = FMath::Clamp(EngineRpm / 3200.f, 0.f, 1.f);
	return M;
}

FSKBioacousticMix USKBioacousticParameterDriver::UpdateMix(float TimeOfDayHours,
	float RainIntensity01, float BoatSpeedCmPerSec, float EngineRpm, float DistanceToBankCm)
{
	CurrentMix = ComputeMix(TimeOfDayHours, RainIntensity01, BoatSpeedCmPerSec,
		EngineRpm, DistanceToBankCm);
	return CurrentMix;
}
