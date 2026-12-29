#include "SKWorldExpansionComponent.h"
USKWorldExpansionComponent::USKWorldExpansionComponent(){PrimaryComponentTick.bCanEverTick=false;}

FName USKWorldExpansionComponent::BranchAt(FVector P) const { if(P.Y>18000.f) return TEXT("AnakSungaiHulu"); if(P.Y<-18000.f) return TEXT("MuaraBakau"); if(P.X>12000.f) return TEXT("RawaGambut"); return TEXT("SungaiUtama"); }
float USKWorldExpansionComponent::TravelMinutes(FName From,FName To) const { return From==To?2.f:18.f; }

