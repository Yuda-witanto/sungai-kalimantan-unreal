#include "SKBubuComponent.h"
void USKBubuComponent::ActivateSystem(){ ActivityFactor=FMath::Clamp(ActivityFactor,0.1f,3.f); }
