#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"

#include "SKFishDetailComponent.generated.h"
/** Ikan detail: ukuran, umur, kondisi, trofi, rilis, tag. */
UCLASS(ClassGroup=(SungaiKalimantan),meta=(BlueprintSpawnableComponent))
class USKFishDetailComponent : public UActorComponent
{ GENERATED_BODY()
public:
 USKFishDetailComponent();

 UFUNCTION(BlueprintCallable) FName SizeClass(FName Species,float Kg) const;
 UFUNCTION(BlueprintCallable) int32 TrophyScore(float Kg,bool bRare) const;

};
