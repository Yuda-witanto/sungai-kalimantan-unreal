#include "SKCharacterStatsComponent.h"
#include "Math/UnrealMathUtility.h"

USKCharacterStatsComponent::USKCharacterStatsComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
}

void USKCharacterStatsComponent::TickComponent(float DeltaTime, ELevelTick TickType,
    FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
    TickSurvival(DeltaTime, bIsSwimming);
}

void USKCharacterStatsComponent::AddExperience(int32 XP)
{
    ClampStats();
    if (XP <= 0)
    {
        return;
    }
    if (Stats.Level >= FMath::Max(1, MaxLevel))
    {
        Stats.Experience = 0;
        return;
    }

    int64 RemainingXP = static_cast<int64>(Stats.Experience) + XP;
    while (Stats.Level < FMath::Max(1, MaxLevel))
    {
        const int32 RequiredXP = XPForNextLevel();
        if (RemainingXP < RequiredXP)
        {
            break;
        }

        RemainingXP -= RequiredXP;
        ++Stats.Level;
        Stats.CarryCapacityKg = FMath::Min(Stats.CarryCapacityKg + 2.f, 250.f);
        OnLevelChanged.Broadcast(Stats.Level);
    }

    Stats.Experience = Stats.Level >= FMath::Max(1, MaxLevel)
        ? 0
        : static_cast<int32>(FMath::Clamp<int64>(RemainingXP, 0, MAX_int32));
}

bool USKCharacterStatsComponent::ConsumeStamina(float Amount)
{
    ClampStats();
    if (!FMath::IsFinite(Amount) || Amount < 0.f)
    {
        return false;
    }
    if (Stats.Stamina < Amount)
    {
        OnStaminaExhausted.Broadcast();
        return false;
    }

    Stats.Stamina = FMath::Max(0.f, Stats.Stamina - Amount);
    return true;
}

void USKCharacterStatsComponent::SetSwimming(bool bSwimming)
{
    bIsSwimming = bSwimming;
}

void USKCharacterStatsComponent::TickSurvival(float DeltaSeconds, bool bSwimming)
{
    ClampStats();
    if (!FMath::IsFinite(DeltaSeconds) || DeltaSeconds <= 0.f)
    {
        return;
    }

    const float SafeDelta = FMath::Min(DeltaSeconds, 10.f);
    const float HungerDrain = FMath::IsFinite(HungerDrainPerSecond)
        ? FMath::Max(0.f, HungerDrainPerSecond)
        : 0.f;
    Stats.Hunger = FMath::Max(0.f, Stats.Hunger - HungerDrain * SafeDelta);

    if (bSwimming)
    {
        const float SwimDrain = FMath::IsFinite(SwimStaminaDrainPerSecond)
            ? FMath::Max(0.f, SwimStaminaDrainPerSecond)
            : 0.f;
        Stats.Stamina = FMath::Max(0.f, Stats.Stamina - SwimDrain * SafeDelta);
    }
    else if (Stats.Hunger > 0.f)
    {
        const float Recovery = FMath::IsFinite(StaminaRecoveryPerSecond)
            ? FMath::Max(0.f, StaminaRecoveryPerSecond)
            : 0.f;
        Stats.Stamina = FMath::Min(100.f, Stats.Stamina + Recovery * SafeDelta);
    }
}

void USKCharacterStatsComponent::RestoreStats(const FSKCharacterStats& SavedStats)
{
    Stats = SavedStats;
    ClampStats();
    Stats.Experience = Stats.Level >= MaxLevel
        ? 0
        : FMath::Min(Stats.Experience, XPForNextLevel() - 1);
    OnLevelChanged.Broadcast(Stats.Level);
}

void USKCharacterStatsComponent::GrantCatchExperience(const FSKCatchResult& Catch)
{
    if (Catch.SpeciesId.IsNone() || !FMath::IsFinite(Catch.WeightKg) || Catch.WeightKg <= 0.f)
    {
        return;
    }

    const int32 XP = 10 + FMath::RoundToInt(Catch.WeightKg * 5.f) +
        (Catch.bRare ? 15 : 0);
    AddExperience(XP);
}

int32 USKCharacterStatsComponent::XPForNextLevel() const
{
    const int64 Level = FMath::Max(1, Stats.Level);
    const int64 RequiredXP = 200 * Level - 100;
    return static_cast<int32>(FMath::Clamp<int64>(RequiredXP, 1, MAX_int32));
}

void USKCharacterStatsComponent::ClampStats()
{
    Stats.Stamina = FMath::IsFinite(Stats.Stamina)
        ? FMath::Clamp(Stats.Stamina, 0.f, 100.f)
        : 0.f;
    Stats.Hunger = FMath::IsFinite(Stats.Hunger)
        ? FMath::Clamp(Stats.Hunger, 0.f, 100.f)
        : 0.f;
    Stats.SwimSpeed = FMath::IsFinite(Stats.SwimSpeed)
        ? FMath::Clamp(Stats.SwimSpeed, 0.f, 1000.f)
        : 220.f;
    Stats.CarryCapacityKg = FMath::IsFinite(Stats.CarryCapacityKg)
        ? FMath::Clamp(Stats.CarryCapacityKg, 0.f, 250.f)
        : 25.f;
    MaxLevel = FMath::Clamp(MaxLevel, 1, 100);
    Stats.Level = FMath::Clamp(Stats.Level, 1, MaxLevel);
    Stats.Experience = FMath::Max(0, Stats.Experience);
}
