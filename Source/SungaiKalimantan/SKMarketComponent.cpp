#include "SKMarketComponent.h"

int32 USKMarketComponent::QuoteCatch(const FSKCatchResult& C) const{const float* D=DemandBySpecies.Find(C.SpeciesId);return FMath::RoundToInt(C.ValueRupiah*BaseMultiplier*(D?*D:1.f));}
void USKMarketComponent::AdvanceMarket(float R){BaseMultiplier=FMath::Clamp(0.85f+R*0.4f,0.7f,1.4f);}
