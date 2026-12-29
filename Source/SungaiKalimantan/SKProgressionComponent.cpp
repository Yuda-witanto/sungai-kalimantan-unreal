#include "SKProgressionComponent.h"

FText USKProgressionComponent::TitleForLevel(int32 L) const{return Levels.IsValidIndex(L-1)?Levels[L-1].Title:FText::FromString(TEXT("Nelayan Sungai"));}
float USKProgressionComponent::ToolBonus(ESKTool T,int32 L) const{if(!Levels.IsValidIndex(L-1))return 0.f;return T==ESKTool::Pancing?Levels[L-1].RodBonus:(T==ESKTool::Jala?Levels[L-1].NetBonus:Levels[L-1].TrapBonus);}
