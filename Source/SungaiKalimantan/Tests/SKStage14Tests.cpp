#include "Misc/AutomationTest.h"
#include "System/SKAndroidGraphicsSettings.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSKStage14VisualProfileTest,
	"SungaiKalimantan.Stage14.VisualProfiles",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FSKStage14VisualProfileTest::RunTest(const FString&)
{
	const FString ProfileJson = TEXT("{\"profiles\":{")
		TEXT("\"low30\":{\"resolution_scale\":62,\"fps\":30,\"shadow\":0,\"foliage_percent\":35,\"view_m\":240,\"mist\":false,\"water_reflections\":false,\"exposure_ev\":0,\"camera_fov\":72,\"camera_shake\":false,\"rain_particles_per_second\":0,\"leaf_fall_per_second\":0,\"fireflies_per_100m2\":0,\"smoke_per_second\":0,\"budget\":{\"draw_calls\":400,\"triangles_visible\":450000,\"texture_memory_mb\":400}},")
		TEXT("\"balanced30\":{\"resolution_scale\":78,\"fps\":30,\"shadow\":1,\"foliage_percent\":60,\"view_m\":420,\"mist\":true,\"water_reflections\":true,\"exposure_ev\":0,\"camera_fov\":72,\"camera_shake\":false,\"rain_particles_per_second\":120,\"leaf_fall_per_second\":2,\"fireflies_per_100m2\":4,\"smoke_per_second\":1,\"budget\":{\"draw_calls\":650,\"triangles_visible\":900000,\"texture_memory_mb\":650}},")
		TEXT("\"high60\":{\"resolution_scale\":100,\"fps\":60,\"shadow\":2,\"foliage_percent\":85,\"view_m\":700,\"mist\":true,\"water_reflections\":true,\"exposure_ev\":0,\"camera_fov\":74,\"camera_shake\":true,\"rain_particles_per_second\":300,\"leaf_fall_per_second\":5,\"fireflies_per_100m2\":10,\"smoke_per_second\":2,\"budget\":{\"draw_calls\":900,\"triangles_visible\":1400000,\"texture_memory_mb\":900}}}}");
	USKAndroidGraphicsSettings* Settings = NewObject<USKAndroidGraphicsSettings>();
	TestTrue(TEXT("all quality profiles load atomically"), Settings->LoadProfilesJson(ProfileJson));
	FSKGraphicsProfile High = Settings->ApplyPreset(ESKGraphicsPreset::High60);
	TestEqual(TEXT("high preset enables 60 fps"), High.TargetFPS, 60);
	TestEqual(TEXT("high preset allows denser fireflies"), High.FirefliesPer100m2, 10);
	TestEqual(TEXT("high preset exposes its draw-call budget"), High.DrawCallsBudget, 900);
	TestTrue(TEXT("high preset allows camera shake"), High.bCameraShake);
	FSKGraphicsProfile Saver = Settings->ApplyBatterySaver(true);
	TestEqual(TEXT("battery saver uses low frame budget"), Saver.TargetFPS, 30);
	TestTrue(TEXT("battery saver state is retained"), Settings->bBatterySaver);
	TestFalse(TEXT("battery saver disables costly reflections"), Saver.bWaterReflections);
	TestFalse(TEXT("invalid profile update is rejected"), Settings->LoadProfilesJson(TEXT("{\"profiles\":{}}")));
	TestEqual(TEXT("invalid data preserves last valid profile"), Settings->ApplyPreset(ESKGraphicsPreset::High60).TargetFPS, 60);
	return true;
}
