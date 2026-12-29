#include "SKInventoryComponent.h"
#include "SKCharacterStatsComponent.h"
#include "GameFramework/Actor.h"

USKInventoryComponent::USKInventoryComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

bool USKInventoryComponent::AddCatch(const FSKCatchResult& Catch)
{
    TArray<FSKCatchResult> NewCatches;
    NewCatches.Add(Catch);
    return AddCatches(NewCatches);
}

bool USKInventoryComponent::AddCatches(const TArray<FSKCatchResult>& NewCatches)
{
    if (NewCatches.IsEmpty())
    {
        return false;
    }

    for (const FSKCatchResult& Catch : NewCatches)
    {
        if (Catch.SpeciesId.IsNone() || !FMath::IsFinite(Catch.WeightKg) ||
            Catch.WeightKg <= 0.f || Catch.ValueRupiah < 0)
        {
            UE_LOG(LogTemp, Warning, TEXT("Rejected invalid catch data before adding it to inventory."));
            return false;
        }
    }

    if (!CanAddCatches(NewCatches))
    {
        OnCarryCapacityReached.Broadcast();
        return false;
    }

    Catches.Append(NewCatches);
    for (const FSKCatchResult& Catch : NewCatches)
    {
        OnCatchAdded.Broadcast(Catch);
    }
    return true;
}

bool USKInventoryComponent::CanAddCatches(const TArray<FSKCatchResult>& NewCatches) const
{
    double AddedWeight = 0.0;
    for (const FSKCatchResult& Catch : NewCatches)
    {
        if (Catch.SpeciesId.IsNone() || !FMath::IsFinite(Catch.WeightKg) ||
            Catch.WeightKg <= 0.f || Catch.ValueRupiah < 0)
        {
            return false;
        }
        AddedWeight += static_cast<double>(Catch.WeightKg);
    }

    const AActor* Owner = GetOwner();
    const USKCharacterStatsComponent* CharacterStats = Owner
        ? Owner->FindComponentByClass<USKCharacterStatsComponent>()
        : nullptr;
    if (!CharacterStats)
    {
        return true;
    }

    const float CapacityKg = CharacterStats->Stats.CarryCapacityKg;
    if (!FMath::IsFinite(CapacityKg) || CapacityKg < 0.f)
    {
        return false;
    }
    return static_cast<double>(GetTotalWeightKg()) + AddedWeight <=
        static_cast<double>(CapacityKg) + static_cast<double>(KINDA_SMALL_NUMBER);
}

int32 USKInventoryComponent::GetTotalValue() const
{
    int64 Total = 0;
    for (const FSKCatchResult& C : Catches)
    {
        Total = FMath::Min<int64>(Total + FMath::Max(0, C.ValueRupiah), MAX_int32);
    }
    return static_cast<int32>(Total);
}

float USKInventoryComponent::GetTotalWeightKg() const
{
    double Total = 0.0;
    for (const FSKCatchResult& Catch : Catches)
    {
        if (FMath::IsFinite(Catch.WeightKg) && Catch.WeightKg > 0.f)
        {
            Total += static_cast<double>(Catch.WeightKg);
        }
    }
    return static_cast<float>(FMath::Min<double>(Total, MAX_flt));
}

int32 USKInventoryComponent::SellAll()
{
    const int32 Total = GetTotalValue();
    MoneyRupiah = static_cast<int32>(FMath::Min<int64>(
        static_cast<int64>(FMath::Max(0, MoneyRupiah)) + Total, MAX_int32));
    Catches.Empty();
    return Total;
}
