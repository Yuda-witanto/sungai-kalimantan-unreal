#include "SKPhotoEncyclopediaAchievementComponent.h"
USKPhotoEncyclopediaAchievementComponent::USKPhotoEncyclopediaAchievementComponent(){PrimaryComponentTick.bCanEverTick=false;}

bool USKPhotoEncyclopediaAchievementComponent::Discover(FName S){ bool New=!Discovered.Contains(S); Discovered.Add(S); if(Discovered.Num()>=10)Unlock(TEXT("PenjelajahSungai")); return New; }
void USKPhotoEncyclopediaAchievementComponent::TakePhoto(){ Photos++; if(Photos>=20)Unlock(TEXT("FotograferHutan")); }
bool USKPhotoEncyclopediaAchievementComponent::Unlock(FName Id){ bool New=!Achievements.Contains(Id); Achievements.Add(Id); return New; }

