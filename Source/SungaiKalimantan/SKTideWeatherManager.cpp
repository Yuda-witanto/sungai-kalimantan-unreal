#include "SKTideWeatherManager.h"
void ASKTideWeatherManager::ActivateSystem(){ ActivityFactor=FMath::Clamp(ActivityFactor,0.1f,3.f); }
