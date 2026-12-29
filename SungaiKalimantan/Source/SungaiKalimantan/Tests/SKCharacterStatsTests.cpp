#if WITH_DEV_AUTOMATION_TESTS

#include "SKCharacterStatsComponent.h"
#include "Misc/AutomationTest.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSKCharacterStatsProgressionTest,
    "SungaiKalimantan.CharacterStats.ProgressionAndStamina",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FSKCharacterStatsProgressionTest::RunTest(const FString& Parameters)
{
    static_cast<void>(Parameters);
    USKCharacterStatsComponent* Stats = NewObject<USKCharacterStatsComponent>();

    Stats->AddExperience(100);
    TestEqual(TEXT("100 XP reaches level two"), Stats->Stats.Level, 2);
    TestEqual(TEXT("Level-two threshold follows cumulative progression data"),
        Stats->XPForNextLevel(), 300);
    TestEqual(TEXT("Level-up increases carry capacity"), Stats->Stats.CarryCapacityKg, 27.f);

    Stats->AddExperience(299);
    TestEqual(TEXT("Partial XP remains on the current level"), Stats->Stats.Experience, 299);
    Stats->AddExperience(1);
    TestEqual(TEXT("Next level threshold is reached across separate catches"), Stats->Stats.Level, 3);

    Stats->Stats.Stamina = 5.f;
    TestFalse(TEXT("Stamina cannot be consumed below zero"), Stats->ConsumeStamina(6.f));
    TestTrue(TEXT("Available stamina can be consumed"), Stats->ConsumeStamina(3.f));
    TestEqual(TEXT("Stamina is reduced by the action cost"), Stats->Stats.Stamina, 2.f);
    TestFalse(TEXT("Negative stamina cost is rejected"), Stats->ConsumeStamina(-1.f));

    Stats->Stats.Hunger = 0.f;
    Stats->TickSurvival(10.f, false);
    TestEqual(TEXT("Exhausted hunger prevents stamina recovery"), Stats->Stats.Stamina, 2.f);
    Stats->Stats.Hunger = 100.f;
    Stats->TickSurvival(10.f, true);
    TestEqual(TEXT("Swimming drains stamina"), Stats->Stats.Stamina, 0.f);
    TestTrue(TEXT("Survival time drains hunger"), Stats->Stats.Hunger < 100.f);
    return true;
}

#endif
