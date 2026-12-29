#include "SKBoatPawn.h"
void ASKBoatPawn::ActivateSystem(){ ActivityFactor=FMath::Clamp(ActivityFactor,0.1f,3.f); }
