#include "SKInventoryComponent.h"

USKInventoryComponent::USKInventoryComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void USKInventoryComponent::AddCatch(const FSKCatchResult& Catch)
{
    Catches.Add(Catch);
    OnCatchAdded.Broadcast(Catch);
}

int32 USKInventoryComponent::GetTotalValue() const
{
    int32 Total = 0;
    for (const FSKCatchResult& C : Catches) { Total += C.ValueRupiah; }
    return Total;
}

int32 USKInventoryComponent::SellAll()
{
    const int32 Total = GetTotalValue();
    MoneyRupiah += Total;
    Catches.Empty();
    return Total;
}
