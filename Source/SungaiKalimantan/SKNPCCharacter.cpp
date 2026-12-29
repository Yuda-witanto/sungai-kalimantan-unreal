#include "SKNPCCharacter.h"
ASKNPCCharacter::ASKNPCCharacter(){PrimaryActorTick.bCanEverTick=false;}
FText ASKNPCCharacter::GreetingForHour(float H) const{if(Profile.Greetings.Num()==0)return FText::FromString(TEXT("Selamat datang di kampung sungai."));int32 I=(H<11.f?0:(H<17.f?1:2))%Profile.Greetings.Num();return Profile.Greetings[I];}
bool ASKNPCCharacter::IsMarketOpen(float H) const{return Profile.Role==ESKNPCRole::Pengepul&&H>=5.f&&H<=11.f;}
