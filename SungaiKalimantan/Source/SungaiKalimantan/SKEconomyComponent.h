#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SKTypes.h"
#include "SKEconomyComponent.generated.h"
UCLASS(ClassGroup=(SungaiKalimantan),meta=(BlueprintSpawnableComponent))
class SUNGAIKALIMANTAN_API USKEconomyComponent:public UActorComponent{GENERATED_BODY()public:
 UPROPERTY(EditAnywhere,BlueprintReadWrite)float MarketMultiplier=1.f;
 UFUNCTION(BlueprintCallable)int32 PriceFor(const FSKCatchResult& C) const;
 UFUNCTION(BlueprintCallable)void AdvanceMarketDay();};
