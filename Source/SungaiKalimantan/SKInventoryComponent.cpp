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
    if (MoneyRupiah < 0) { return 0; }
    int64 Total = 0;
    for (const FSKCatchResult& Catch : Catches)
    {
        if (Catch.SpeciesId.IsNone() || Catch.ValueRupiah < 0 ||
            Total > MAX_int32 - MoneyRupiah - static_cast<int64>(Catch.ValueRupiah)) { return 0; }
        Total += Catch.ValueRupiah;
    }
    MoneyRupiah += static_cast<int32>(Total);
    Catches.Empty();
    return static_cast<int32>(Total);
}

int32 USKInventoryComponent::SellAllAtMarket(USKMarketComponent* Market)
{
    if (Market) { Market->RefreshEnvironmentalConditions(); }
    if (MoneyRupiah < 0 || (Market && !Market->IsMarketStateValid())) { return 0; }
    int64 Total = 0;
    for (const FSKCatchResult& C : Catches)
    {
        const int32 Quote = Market ? Market->QuoteCatch(C) : C.ValueRupiah;
        if (C.SpeciesId.IsNone() || Quote < 0 ||
            Total > MAX_int32 - MoneyRupiah - static_cast<int64>(Quote)) { return 0; }
        Total += Quote;
    }
    MoneyRupiah += static_cast<int32>(Total);
    Catches.Empty();
    return static_cast<int32>(Total);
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
