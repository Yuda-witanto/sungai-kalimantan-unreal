#include "SKSeasonWeatherComponent.h"
USKSeasonWeatherComponent::USKSeasonWeatherComponent(){PrimaryComponentTick.bCanEverTick=false;}

void USKSeasonWeatherComponent::AdvanceDay(int32 D){ Season=(D<120||D>300)?TEXT("Hujan"):TEXT("Kemarau"); Rain01=Season==TEXT("Hujan")?0.75f:0.2f; Flood01=FMath::Clamp(Rain01-0.35f,0.f,1.f); WindKmh=12.f+Rain01*38.f; }
bool USKSeasonWeatherComponent::IsDangerous() const { return Flood01>0.55f||WindKmh>45.f; }

