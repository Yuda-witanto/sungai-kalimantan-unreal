#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"

#include "SKReputationMarketEventComponent.generated.h"
/** Reputasi desa, event pasar, festival ikan, permintaan musiman. */
UCLASS(ClassGroup=(SungaiKalimantan),meta=(BlueprintSpawnableComponent))
class USKReputationMarketEventComponent : public UActorComponent
{ GENERATED_BODY()
public:
 USKReputationMarketEventComponent();

 UPROPERTY(BlueprintReadOnly) TMap<FName,int32> Reputation;
 UFUNCTION(BlueprintCallable) float PriceMultiplier(FName Village,FName Event) const;
 UFUNCTION(BlueprintCallable) void AddReputation(FName Village,int32 Delta);

};
