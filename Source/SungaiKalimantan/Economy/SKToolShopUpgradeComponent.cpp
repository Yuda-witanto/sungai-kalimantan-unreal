#include "SKToolShopUpgradeComponent.h"
USKToolShopUpgradeComponent::USKToolShopUpgradeComponent(){PrimaryComponentTick.bCanEverTick=false;}

namespace
{
bool IsKnownUpgrade(FName Item)
{
 static const FName Items[]={FName(TEXT("PancingBambu")),FName(TEXT("PancingKarbon")),FName(TEXT("JalaNilon")),
  FName(TEXT("BubuRotan")),FName(TEXT("BubuKawat")),FName(TEXT("PerangkapKepiting")),FName(TEXT("MesinKlotok")),
  FName(TEXT("LampuKepala")),FName(TEXT("KotakEs"))};
 for(const FName Known:Items)if(Known==Item)return true;
 return false;
}
}
int32 USKToolShopUpgradeComponent::Price(FName I) const {
 const int32 L=Levels.FindRef(I);
 if(!IsKnownUpgrade(I)||L<0||L>=5)return 0;
 return static_cast<int32>(75000LL*(L+1)*(L+1));
}
bool USKToolShopUpgradeComponent::Upgrade(FName I,int32& R){
 const int32 P=Price(I);
 if(P<=0||R<P)return false;
 R-=P;Levels.FindOrAdd(I)++;return true;
}

