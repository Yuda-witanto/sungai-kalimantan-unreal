#include "SKSaveIntegrityComponent.h"
USKSaveIntegrityComponent::USKSaveIntegrityComponent(){PrimaryComponentTick.bCanEverTick=false;}

int64 USKSaveIntegrityComponent::Checksum(int64 R,int32 I,int32 V) const { return (R*1315423911LL) ^ (int64(I)*2654435761LL) ^ (int64(V)*97LL); }
bool USKSaveIntegrityComponent::Verify(int64 R,int32 I,int32 V,int64 E) const { return Checksum(R,I,V)==E && R>=0 && I>=0; }

