#include "SKEconomyComponent.h"
int32 USKEconomyComponent::PriceFor(const FSKCatchResult& C) const{return FMath::RoundToInt(C.ValueRupiah*MarketMultiplier);}
void USKEconomyComponent::AdvanceMarketDay(){MarketMultiplier=FMath::Clamp(MarketMultiplier+FMath::FRandRange(-0.15f,0.15f),0.7f,1.6f);}
