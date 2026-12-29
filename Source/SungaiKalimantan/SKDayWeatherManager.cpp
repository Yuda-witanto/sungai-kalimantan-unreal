#include "SKDayWeatherManager.h"

ASKDayWeatherManager::ASKDayWeatherManager()
{
    PrimaryActorTick.bCanEverTick = true;
}

void ASKDayWeatherManager::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    DayMinutes += DeltaSeconds * (60.f / 45.f);
    if (DayMinutes >= 1440.f) { DayMinutes -= 1440.f; }

    WeatherTimer -= DeltaSeconds;
    if (WeatherTimer <= 0.f)
    {
        WeatherTimer = FMath::RandRange(75.f, 130.f);
        RollWeather();
    }
    // Blueprint turunan membaca DayMinutes untuk memutar DirectionalLight,
    // mengatur SkyAtmosphere, ExponentialHeightFog, dan sistem hujan Niagara.
}

void ASKDayWeatherManager::RollWeather()
{
    const float Roll = FMath::FRand();
    ESKWeather Next = Weather;
    if (Weather == ESKWeather::Cerah)        { Next = Roll < 0.45f ? ESKWeather::Mendung : ESKWeather::Cerah; }
    else if (Weather == ESKWeather::Mendung) { Next = Roll < 0.45f ? ESKWeather::Hujan : (Roll < 0.8f ? ESKWeather::Cerah : ESKWeather::Mendung); }
    else                                     { Next = Roll < 0.6f ? ESKWeather::Mendung : ESKWeather::Hujan; }
    if (Next != Weather)
    {
        Weather = Next;
        OnWeatherChanged.Broadcast(Weather);
    }
}

float ASKDayWeatherManager::GetActivityFactor() const
{
    const float Hour = DayMinutes / 60.f;
    float Factor = 1.f;
    if ((Hour > 5.f && Hour < 8.5f) || (Hour > 16.5f && Hour < 19.5f)) { Factor *= 1.7f; }
    if (Weather == ESKWeather::Hujan)   { Factor *= 1.45f; }
    if (Weather == ESKWeather::Mendung) { Factor *= 1.15f; }
    if (Hour >= 21.f || Hour < 4.5f)    { Factor *= 0.75f; }
    return Factor;
}
