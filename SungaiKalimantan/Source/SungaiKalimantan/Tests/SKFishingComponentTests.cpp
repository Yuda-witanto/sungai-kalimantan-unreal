#if WITH_DEV_AUTOMATION_TESTS

#include "SKFishingComponent.h"
#include "Misc/AutomationTest.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSKFishingRollCatchWeightsTest,
    "SungaiKalimantan.Fishing.RollCatchWeights",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FSKFishingRollCatchWeightsTest::RunTest(const FString& Parameters)
{
    static_cast<void>(Parameters);

    UDataTable* Table = NewObject<UDataTable>();
    Table->RowStruct = FSKSpeciesRow::StaticStruct();

    FSKSpeciesRow ZeroWeightSpecies;
    ZeroWeightSpecies.DisplayName = FText::FromString(TEXT("Tidak bisa ditangkap"));
    ZeroWeightSpecies.MinWeightKg = 0.1f;
    ZeroWeightSpecies.MaxWeightKg = 1.f;
    ZeroWeightSpecies.RodWeight = 0.f;
    Table->AddRow(FName(TEXT("ZeroWeight")), ZeroWeightSpecies);

    FSKSpeciesRow CatchableSpecies;
    CatchableSpecies.DisplayName = FText::FromString(TEXT("Ikan uji"));
    CatchableSpecies.MinWeightKg = 0.2f;
    CatchableSpecies.MaxWeightKg = 1.2f;
    CatchableSpecies.PricePerKg = 10000;
    CatchableSpecies.RodWeight = 1.f;
    Table->AddRow(FName(TEXT("Catchable")), CatchableSpecies);

    for (int32 Attempt = 0; Attempt < 32; ++Attempt)
    {
        const FSKCatchResult Catch = USKFishingComponent::RollCatch(Table, ESKTool::Pancing);
        TestTrue(TEXT("Only positive-weight species can be selected"),
            Catch.SpeciesId == FName(TEXT("Catchable")));
        TestTrue(TEXT("Generated catch has positive weight"), Catch.WeightKg > 0.f);
    }

    const FSKCatchResult NoNetCatch = USKFishingComponent::RollCatch(Table, ESKTool::Jala);
    TestTrue(TEXT("An empty tool pool returns no catch"), NoNetCatch.SpeciesId.IsNone());
    return true;
}

#endif
