#include "SKCharacterStatsComponent.h"
#include "Dom/JsonObject.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

USKCharacterStatsComponent::USKCharacterStatsComponent(){PrimaryComponentTick.bCanEverTick=true;}
void USKCharacterStatsComponent::AddExperience(int32 XP){Stats.Level=FMath::Max(Stats.Level,1);Stats.Experience=static_cast<int32>(FMath::Min<int64>(MAX_int32,static_cast<int64>(Stats.Experience)+FMath::Max(0,XP)));while(Stats.Level<MAX_int32&&Stats.Experience>=XPForNextLevel()){Stats.Experience-=XPForNextLevel();Stats.Level++;Stats.CarryCapacityKg=FMath::Min(100000.f,Stats.CarryCapacityKg+2.f);}}
bool USKCharacterStatsComponent::ConsumeStamina(float A){if(!FMath::IsFinite(A)||A<0.f||Stats.Stamina<A)return false;Stats.Stamina-=A;return true;}
void USKCharacterStatsComponent::TickSurvival(float D,bool Swim)
{
 if(!bNeedsEnabled||!FMath::IsFinite(D)||D<=0.f)return;
 Stats.Hunger=FMath::Clamp(Stats.Hunger-D*HungerLossPerMinute/60.f,0.f,100.f);
 const float Regen=bRestingAtDock?DockRestStaminaPerMinute:(Swim?-StaminaLossPerMinuteSwimming:StaminaRegenPerMinute);
 Stats.Stamina=FMath::Clamp(Stats.Stamina+D*Regen/60.f,0.f,100.f);
}
int32 USKCharacterStatsComponent::XPForNextLevel() const{return static_cast<int32>(FMath::Min<int64>(MAX_int32,100LL*FMath::Max(Stats.Level,1)*FMath::Max(Stats.Level,1)));}

void USKCharacterStatsComponent::TickComponent(float DeltaSeconds,ELevelTick TickType,FActorComponentTickFunction* ThisTickFunction)
{
 Super::TickComponent(DeltaSeconds,TickType,ThisTickFunction);
 const ACharacter* Character=Cast<ACharacter>(GetOwner());
 const bool bSwimming=Character&&Character->GetCharacterMovement()&&
  Character->GetCharacterMovement()->IsSwimming();
 TickSurvival(DeltaSeconds,bSwimming);
}

bool USKCharacterStatsComponent::LoadNeedsJson(const FString& Json)
{
 TSharedPtr<FJsonObject> Root;
 bool bEnabled=false;
 double Hunger=0,Regen=0,SwimLoss=0,MealHunger=0,MealStamina=0,DockRegen=0,MinimumHunger=0;
 if(!FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Json),Root)||!Root.IsValid()||
    !Root->TryGetBoolField(TEXT("enabled"),bEnabled)||
    !Root->TryGetNumberField(TEXT("hunger_loss_per_minute"),Hunger)||
    !Root->TryGetNumberField(TEXT("stamina_regen_per_minute_resting"),Regen)||
    !Root->TryGetNumberField(TEXT("stamina_loss_per_minute_swimming"),SwimLoss)||
    !Root->TryGetNumberField(TEXT("meal_hunger_restore"),MealHunger)||
    !Root->TryGetNumberField(TEXT("meal_stamina_restore"),MealStamina)||
    !Root->TryGetNumberField(TEXT("dock_rest_stamina_per_minute"),DockRegen)||
    !Root->TryGetNumberField(TEXT("minimum_hunger_for_activity"),MinimumHunger))return false;
 const double Values[]={Hunger,Regen,SwimLoss,MealHunger,MealStamina,DockRegen,MinimumHunger};
 for(double Value:Values)if(!FMath::IsFinite(Value)||Value<0||Value>1000)return false;
 bNeedsEnabled=bEnabled;HungerLossPerMinute=static_cast<float>(Hunger);
 StaminaRegenPerMinute=static_cast<float>(Regen);StaminaLossPerMinuteSwimming=static_cast<float>(SwimLoss);
 MealHungerRestore=static_cast<float>(MealHunger);MealStaminaRestore=static_cast<float>(MealStamina);
 DockRestStaminaPerMinute=static_cast<float>(DockRegen);MinimumHungerForActivity=static_cast<float>(MinimumHunger);
 return true;
}

bool USKCharacterStatsComponent::EatMeal()
{
 if(!bNeedsEnabled||!FMath::IsFinite(Stats.Hunger)||!FMath::IsFinite(Stats.Stamina)||
    (Stats.Hunger>=100.f&&Stats.Stamina>=100.f))return false;
 Stats.Hunger=FMath::Clamp(Stats.Hunger+MealHungerRestore,0.f,100.f);
 Stats.Stamina=FMath::Clamp(Stats.Stamina+MealStaminaRestore,0.f,100.f);
 return true;
}

void USKCharacterStatsComponent::SetRestingAtDock(bool bResting){bRestingAtDock=bResting;}
bool USKCharacterStatsComponent::CanPerformActivity() const
{
 return !bNeedsEnabled||(Stats.Stamina>0.f&&Stats.Hunger>=MinimumHungerForActivity);
}
