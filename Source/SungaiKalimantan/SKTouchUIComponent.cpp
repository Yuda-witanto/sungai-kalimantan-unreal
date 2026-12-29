#include "SKTouchUIComponent.h"

FVector2D USKTouchUIComponent::NormalizeJoystick(FVector2D R) const{return R.Size()<JoystickDeadZone?FVector2D::ZeroVector:R.GetClampedToMaxSize(1.f);}
FText USKTouchUIComponent::ContextActionLabel(ESKTool T,bool W,bool N) const{if(N)return FText::FromString(TEXT("Bicara"));if(!W)return FText::FromString(TEXT("Dekati air"));return T==ESKTool::Pancing?FText::FromString(TEXT("Lempar pancing")):(T==ESKTool::Jala?FText::FromString(TEXT("Tebar jala")):FText::FromString(TEXT("Pasang bubu")));}
