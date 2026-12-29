#include "SKMinimapComponent.h"

void USKMinimapComponent::AddMarker(FSKMinimapMarker M){Markers.Add(M);}
FVector2D USKMinimapComponent::WorldToMinimapUV(FVector W) const{return FVector2D(FMath::Clamp(0.5f+W.X/(2.f*WorldExtentCm),0.f,1.f),FMath::Clamp(0.5f-W.Y/(2.f*WorldExtentCm),0.f,1.f));}
