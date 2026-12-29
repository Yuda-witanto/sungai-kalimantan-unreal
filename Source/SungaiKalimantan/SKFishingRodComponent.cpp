#include "SKFishingRodComponent.h"
void USKFishingRodComponent::ActivateSystem(){ ActivityFactor=FMath::Clamp(ActivityFactor,0.1f,3.f); }
