#include "SKFishDetailComponent.h"
USKFishDetailComponent::USKFishDetailComponent(){PrimaryComponentTick.bCanEverTick=false;}

FName USKFishDetailComponent::SizeClass(FName S,float Kg) const { (void)S; if(Kg<0.3f)return TEXT("Kecil"); if(Kg<2.f)return TEXT("Sedang"); if(Kg<8.f)return TEXT("Besar"); return TEXT("Raksasa"); }
int32 USKFishDetailComponent::TrophyScore(float Kg,bool R) const { return FMath::RoundToInt(Kg*10.f)+(R?250:0); }

