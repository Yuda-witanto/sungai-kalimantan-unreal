#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"

#include "SKSeasonWeatherComponent.generated.h"
/** Musim hujan/kemarau, banjir, badai, kabut asap, gelombang. */
UCLASS(ClassGroup=(SungaiKalimantan),meta=(BlueprintSpawnableComponent))
class USKSeasonWeatherComponent : public UActorComponent
{ GENERATED_BODY()
public:
 USKSeasonWeatherComponent();

 UPROPERTY(BlueprintReadOnly) FName Season; UPROPERTY(BlueprintReadOnly) float Rain01=0.f; UPROPERTY(BlueprintReadOnly) float Flood01=0.f; UPROPERTY(BlueprintReadOnly) float WindKmh=0.f;
 UFUNCTION(BlueprintCallable) void AdvanceDay(int32 DayOfYear);
 UFUNCTION(BlueprintCallable) bool IsDangerous() const;

};
