#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SKDayWeatherManager.generated.h"

UENUM(BlueprintType)
enum class ESKWeather : uint8 { Cerah, Mendung, Hujan };

/** Siklus waktu (1 jam game = 45 detik nyata) + cuaca; menggerakkan matahari,
 *  kabut, hujan Niagara, dan faktor aktivitas ikan. */
UCLASS(Blueprintable)
class ASKDayWeatherManager : public AActor
{
    GENERATED_BODY()

public:
    ASKDayWeatherManager();
    virtual void Tick(float DeltaSeconds) override;

    UPROPERTY(BlueprintReadOnly, Category = "SungaiKalimantan")
    float DayMinutes = 7.f * 60.f + 20.f;

    UPROPERTY(BlueprintReadOnly, Category = "SungaiKalimantan")
    ESKWeather Weather = ESKWeather::Cerah;

    UFUNCTION(BlueprintPure, Category = "SungaiKalimantan")
    float GetActivityFactor() const;

    DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnWeatherChanged, ESKWeather, NewWeather);
    UPROPERTY(BlueprintAssignable, Category = "SungaiKalimantan")
    FOnWeatherChanged OnWeatherChanged;

private:
    float WeatherTimer = 80.f;
    void RollWeather();
};
