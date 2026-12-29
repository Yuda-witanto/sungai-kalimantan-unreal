// Unit test deterministik hidro/ekologi/senar/audio (ADR-0001: tiap fungsi
// fisika/ekologi baru wajib punya verifikasi). Jalan di editor:
// Window > Test Automation > SungaiKalimantan.
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "Hydro/SKRiverFlowFieldSubsystem.h"
#include "Hydro/SKKlotokBuoyancyComponent.h"
#include "Ecology/SKHabitatSpawnSubsystem.h"
#include "Fishing/SKLineTensionComponent.h"
#include "Audio/SKBioacousticParameterDriver.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSKRiverFlowTest,
	"SungaiKalimantan.Hydro.RiverFlow", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FSKRiverFlowTest::RunTest(const FString&)
{
	const TArray<FVector> Line = USKRiverFlowFieldSubsystem::CenterlineCm();
	const FVector Center = Line[6];
	const FSKRiverSample Mid = USKRiverFlowFieldSubsystem::ComputeSample(Center, Line, 1000.f, 450.f, 90.f);
	TestTrue(TEXT("thalweg di sungai"), Mid.bInRiver);
	TestTrue(TEXT("thalweg dalam"), Mid.DepthCm > 400.f);
	TestTrue(TEXT("arus thalweg kuat"), Mid.FlowVelocityCmPerSec.Size() > 80.f);
	const FVector Land = Center + FVector(0.f, 4000.f, 0.f);
	const FSKRiverSample Bank = USKRiverFlowFieldSubsystem::ComputeSample(Land, Line, 1000.f, 450.f, 90.f);
	TestFalse(TEXT("darat bukan sungai"), Bank.bInRiver);
	TestTrue(TEXT("d_bank darat positif"), Bank.DistanceToBankCm > 0.f);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSKBuoyancyTest,
	"SungaiKalimantan.Hydro.Buoyancy", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FSKBuoyancyTest::RunTest(const FString&)
{
	TestEqual(TEXT("probe kering tanpa gaya"),
		USKKlotokBuoyancyComponent::ProbeBuoyancyN(0.f, 45.f, 0.35f, 1000.f), 0.f);
	TestTrue(TEXT("probe penuh = rho*V*g"),
		FMath::IsNearlyEqual(USKKlotokBuoyancyComponent::ProbeBuoyancyN(45.f, 45.f, 0.35f, 1000.f),
			1000.f * 0.35f * 9.81f, 1.f));
	TestTrue(TEXT("drag melawan gerak"),
		USKKlotokBuoyancyComponent::QuadraticDragN(2.f, 900.f) < 0.f);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSKHabitatTest,
	"SungaiKalimantan.Ecology.Habitat", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FSKHabitatTest::RunTest(const FString&)
{
	FSKSpeciesHabitatProfile Baung;
	Baung.SpeciesId = TEXT("Baung"); Baung.PreferredDepthCm = 380.f;
	Baung.PreferredFlowCmPerSec = 25.f; Baung.PeakHour = 20.f;
	FSKHabitatQuery Deep; Deep.DepthCm = 380.f; Deep.FlowCmPerSec = 25.f;
	Deep.TimeOfDayHours = 20.f; Deep.CanopyCover01 = 0.5f;
	FSKHabitatQuery Shallow = Deep; Shallow.DepthCm = 40.f;
	TestTrue(TEXT("lubuk dalam lebih cocok untuk baung"),
		USKHabitatSpawnSubsystem::Suitability(Baung, Deep)
		> USKHabitatSpawnSubsystem::Suitability(Baung, Shallow));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSKLineAudioTest,
	"SungaiKalimantan.FishingAudio.LineAndMix", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FSKLineAudioTest::RunTest(const FString&)
{
	TestEqual(TEXT("senar kendur tanpa tegangan"),
		USKLineTensionComponent::SpringTensionN(-1.f, 0.f, 55.f, 6.f), 0.f);
	TestTrue(TEXT("senar teregang bertegangan"),
		USKLineTensionComponent::SpringTensionN(1.f, 0.f, 55.f, 6.f) > 50.f);
	const FSKBioacousticMix Noon = USKBioacousticParameterDriver::ComputeMix(12.f, 0.f, 0.f, 0.f, -200.f);
	const FSKBioacousticMix Night = USKBioacousticParameterDriver::ComputeMix(21.f, 0.f, 0.f, 0.f, -200.f);
	TestTrue(TEXT("tonggeret siang > malam"), Noon.Cicada > Night.Cicada);
	TestTrue(TEXT("katak malam > siang"), Night.Frog > Noon.Frog);
	return true;
}
#endif
