#include "SKQuestComponent.h"
void USKQuestComponent::ActivateSystem(){ ActivityFactor=FMath::Clamp(ActivityFactor,0.1f,3.f); }
