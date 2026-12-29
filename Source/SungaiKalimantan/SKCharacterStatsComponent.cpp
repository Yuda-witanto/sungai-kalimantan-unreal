#include "SKCharacterStatsComponent.h"

void USKCharacterStatsComponent::AddExperience(int32 XP){Stats.Experience+=FMath::Max(0,XP);while(Stats.Experience>=XPForNextLevel()){Stats.Experience-=XPForNextLevel();Stats.Level++;Stats.CarryCapacityKg+=2.f;}}
bool USKCharacterStatsComponent::ConsumeStamina(float A){if(Stats.Stamina<A)return false;Stats.Stamina-=A;return true;}
void USKCharacterStatsComponent::TickSurvival(float D,bool Swim){Stats.Hunger=FMath::Clamp(Stats.Hunger-D*0.01f,0.f,100.f);Stats.Stamina=FMath::Clamp(Stats.Stamina+(Swim?-D*1.2f:D*0.8f),0.f,100.f);}
int32 USKCharacterStatsComponent::XPForNextLevel() const{return 100*Stats.Level*Stats.Level;}
