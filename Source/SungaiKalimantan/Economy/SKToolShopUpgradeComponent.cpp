#include "SKToolShopUpgradeComponent.h"
USKToolShopUpgradeComponent::USKToolShopUpgradeComponent(){PrimaryComponentTick.bCanEverTick=false;}

int32 USKToolShopUpgradeComponent::Price(FName I) const { int32 L=Levels.FindRef(I); return 75000*(L+1)*(L+1); }
bool USKToolShopUpgradeComponent::Upgrade(FName I,int32& R){ int32 P=Price(I); if(R<P)return false; R-=P; Levels.FindOrAdd(I)++; return true; }

