#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"

#include "SKLocalizationAccessibilityComponent.generated.h"
/** Lokalisasi ID/EN, aksesibilitas teks besar, kontras, getar, satu tangan. */
UCLASS(ClassGroup=(SungaiKalimantan),meta=(BlueprintSpawnableComponent))
class USKLocalizationAccessibilityComponent : public UActorComponent
{ GENERATED_BODY()
public:
 USKLocalizationAccessibilityComponent();

 UPROPERTY(EditAnywhere,BlueprintReadWrite) FName Language; UPROPERTY(EditAnywhere,BlueprintReadWrite) float TextScale=1.f; UPROPERTY(EditAnywhere,BlueprintReadWrite) bool bHighContrast=false; UPROPERTY(EditAnywhere,BlueprintReadWrite) bool bOneHand=false;
 UFUNCTION(BlueprintCallable) FText Localize(FName Key) const;

};
