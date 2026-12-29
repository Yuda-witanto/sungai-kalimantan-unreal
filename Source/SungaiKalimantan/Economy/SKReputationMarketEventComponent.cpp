#include "SKReputationMarketEventComponent.h"
USKReputationMarketEventComponent::USKReputationMarketEventComponent(){PrimaryComponentTick.bCanEverTick=false;}

float USKReputationMarketEventComponent::PriceMultiplier(FName V,FName E) const { float M=1.f+Reputation.FindRef(V)*0.002f; if(E==TEXT("FestivalIkan"))M*=1.35f; if(E==TEXT("Banjir"))M*=1.2f; return FMath::Clamp(M,0.7f,1.8f); }
void USKReputationMarketEventComponent::AddReputation(FName V,int32 D){ Reputation.FindOrAdd(V)=static_cast<int32>(FMath::Clamp<int64>(static_cast<int64>(Reputation.FindRef(V))+D,-100,100)); }

