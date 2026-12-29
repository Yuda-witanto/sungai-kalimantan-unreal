#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"

#include "SKFaunaEcosystemComponent.generated.h"
/** AI predator/ambient: buaya, biawak, enggang, bekantan, orangutan, pesut, kancil. */
UCLASS(ClassGroup=(SungaiKalimantan),meta=(BlueprintSpawnableComponent))
class USKFaunaEcosystemComponent : public UActorComponent
{ GENERATED_BODY()
public:
 USKFaunaEcosystemComponent();

 UFUNCTION(BlueprintCallable) FName Decide(FName Species,float DistToPlayer,bool bNight) const;
 UFUNCTION(BlueprintCallable) float DangerRadius(FName Species) const;

};
