#include "SKMarketComponent.h"

int32 USKMarketComponent::QuoteCatch(const FSKCatchResult& C) const{
 if(C.SpeciesId.IsNone()||C.ValueRupiah<0||!FMath::IsFinite(BaseMultiplier)||BaseMultiplier<0.f)return 0;
 const float* Demand=DemandBySpecies.Find(C.SpeciesId);
 const float Multiplier=Demand?*Demand:1.f;
 if(!FMath::IsFinite(Multiplier)||Multiplier<0.f)return 0;
 const double Quote=static_cast<double>(C.ValueRupiah)*BaseMultiplier*Multiplier;
 const double Rounded=FMath::Min<double>(Quote+0.5,static_cast<double>(MAX_int32));
 return static_cast<int32>(static_cast<int64>(Rounded));
}
void USKMarketComponent::AdvanceMarket(float R){
 if(!FMath::IsFinite(R))return;
 BaseMultiplier=FMath::Clamp(0.85f+FMath::Clamp(R,0.f,1.f)*0.4f,0.7f,1.4f);
}
