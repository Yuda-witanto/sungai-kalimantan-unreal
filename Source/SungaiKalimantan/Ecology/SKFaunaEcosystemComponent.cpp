#include "SKFaunaEcosystemComponent.h"
USKFaunaEcosystemComponent::USKFaunaEcosystemComponent(){PrimaryComponentTick.bCanEverTick=false;}

FName USKFaunaEcosystemComponent::Decide(FName S,float D,bool N) const { if(S==TEXT("BuayaMuara")) return D<900.f?TEXT("Stalk"):TEXT("Bask"); if(S==TEXT("Bekantan")||S==TEXT("Orangutan")) return D<1200.f?TEXT("Flee"):TEXT("Forage"); if(S==TEXT("Pesut")) return TEXT("Surface"); if(S==TEXT("Enggang")) return N?TEXT("Roost"):TEXT("FlyCall"); return D<700.f?TEXT("Flee"):TEXT("Wander"); }
float USKFaunaEcosystemComponent::DangerRadius(FName S) const { return S==TEXT("BuayaMuara")?1400.f:(S==TEXT("Biawak")?500.f:0.f); }

