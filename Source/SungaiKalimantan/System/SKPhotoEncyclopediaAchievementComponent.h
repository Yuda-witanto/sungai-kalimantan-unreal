#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"

#include "SKPhotoEncyclopediaAchievementComponent.generated.h"
/** Foto mode, ensiklopedia spesies, achievement. */
UCLASS(ClassGroup=(SungaiKalimantan),meta=(BlueprintSpawnableComponent))
class USKPhotoEncyclopediaAchievementComponent : public UActorComponent
{ GENERATED_BODY()
public:
 USKPhotoEncyclopediaAchievementComponent();

 UPROPERTY(BlueprintReadOnly) TSet<FName> Discovered; UPROPERTY(BlueprintReadOnly) TSet<FName> Achievements; UPROPERTY(BlueprintReadOnly) int32 Photos=0;
 UFUNCTION(BlueprintCallable) bool Discover(FName Species); UFUNCTION(BlueprintCallable) void TakePhoto(); UFUNCTION(BlueprintCallable) bool Unlock(FName Id);

};
