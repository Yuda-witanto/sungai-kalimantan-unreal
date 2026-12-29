#include "SKLocalizationAccessibilityComponent.h"
USKLocalizationAccessibilityComponent::USKLocalizationAccessibilityComponent(){PrimaryComponentTick.bCanEverTick=false;}

FText USKLocalizationAccessibilityComponent::Localize(FName K) const { if(K==TEXT("Fish")) return FText::FromString(Language==TEXT("en")?TEXT("Fish"):TEXT("Mancing")); if(K==TEXT("Net")) return FText::FromString(Language==TEXT("en")?TEXT("Cast net"):TEXT("Jala")); if(K==TEXT("Trap")) return FText::FromString(Language==TEXT("en")?TEXT("Trap"):TEXT("Bubu")); return FText::FromName(K); }

