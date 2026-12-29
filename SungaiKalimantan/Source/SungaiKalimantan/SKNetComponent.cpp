#include "SKNetComponent.h"
void USKNetComponent::ActivateSystem(){ ActivityFactor=FMath::Clamp(ActivityFactor,0.1f,3.f); }
