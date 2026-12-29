#include "SKInventoryComponent.h"
#include "SKMarketComponent.h"

USKInventoryComponent::USKInventoryComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void USKInventoryComponent::AddCatch(const FSKCatchResult& Catch)
{
    if (Catch.SpeciesId.IsNone() || !FMath::IsFinite(Catch.WeightKg) ||
        Catch.WeightKg <= 0.f || Catch.ValueRupiah < 0)
    {
        return;
    }
    Catches.Add(Catch);
    OnCatchAdded.Broadcast(Catch);
}

int32 USKInventoryComponent::GetTotalValue() const
{
    int64 Total = 0;
    for (const FSKCatchResult& C : Catches) { Total += FMath::Max(0, C.ValueRupiah); }
    return static_cast<int32>(FMath::Min<int64>(Total, MAX_int32));
}

int32 USKInventoryComponent::SellAll()
{
    const int32 Total = FMath::Min(GetTotalValue(), MAX_int32 - FMath::Max(0, MoneyRupiah));
    MoneyRupiah = FMath::Max(0, MoneyRupiah) + Total;
    Catches.Empty();
    return Total;
}

int32 USKInventoryComponent::SellAllAtMarket(USKMarketComponent* Market)
{
    if (Market) { Market->RefreshEnvironmentalConditions(); }
    int64 Total = 0;
    for (const FSKCatchResult& C : Catches) { Total += FMath::Max(0, Market ? Market->QuoteCatch(C) : C.ValueRupiah); }
    const int32 Paid = static_cast<int32>(FMath::Min<int64>(Total, MAX_int32 - FMath::Max(0, MoneyRupiah)));
    MoneyRupiah = FMath::Max(0, MoneyRupiah) + Paid; Catches.Empty(); return Paid;
}
void USKInventoryComponent::RestoreState(const TArray<FSKCatchResult>& InCatches, int32 InMoneyRupiah)
{
    Catches.Reset();
    Goods.Reset();
    for (const FSKCatchResult& Catch : InCatches)
    {
        if (!Catch.SpeciesId.IsNone() && FMath::IsFinite(Catch.WeightKg) &&
            Catch.WeightKg > 0.f && Catch.ValueRupiah >= 0)
        {
            Catches.Add(Catch);
        }
    }
    MoneyRupiah = FMath::Max(0, InMoneyRupiah);
}
