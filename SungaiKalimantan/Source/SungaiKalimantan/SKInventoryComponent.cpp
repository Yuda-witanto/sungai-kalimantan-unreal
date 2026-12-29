#include "SKInventoryComponent.h"

USKInventoryComponent::USKInventoryComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void USKInventoryComponent::AddCatch(const FSKCatchResult& Catch)
{
    if (Catch.SpeciesId.IsNone() || !FMath::IsFinite(Catch.WeightKg) ||
        Catch.WeightKg <= 0.f || Catch.ValueRupiah < 0)
    {
        UE_LOG(LogTemp, Warning, TEXT("Rejected an invalid catch before adding it to inventory."));
        return;
    }
    Catches.Add(Catch);
    OnCatchAdded.Broadcast(Catch);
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

int32 USKInventoryComponent::SellAll()
{
    const int32 Total = GetTotalValue();
    MoneyRupiah = static_cast<int32>(FMath::Min<int64>(
        static_cast<int64>(FMath::Max(0, MoneyRupiah)) + Total, MAX_int32));
    Catches.Empty();
    return Total;
}
