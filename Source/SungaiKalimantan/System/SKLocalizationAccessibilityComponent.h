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
 virtual void BeginPlay() override;

 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan|Accessibility") FName Language=TEXT("id");
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan|Accessibility") float TextScale=1.f;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan|Accessibility") bool bHighContrast=false;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan|Accessibility") bool bOneHand=false;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan|Accessibility") bool bReduceMotion=false;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan|Accessibility") bool bSubtitles=true;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan|Accessibility") bool bVibration=true;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan|Accessibility") bool bBatterySaver=false;
 UFUNCTION(BlueprintCallable) FText Localize(FName Key) const;
 UFUNCTION(BlueprintCallable) bool LoadLocalizationJson(const FString& Json);
 UFUNCTION(BlueprintCallable) void SetLanguage(FName NewLanguage);
 UFUNCTION(BlueprintCallable) void SetAccessibility(float NewTextScale, bool bNewHighContrast,
  bool bNewReduceMotion, bool bNewSubtitles, bool bNewVibration, bool bNewOneHand, bool bNewBatterySaver);

private:
 TMap<FName,FString> IdStrings;
 TMap<FName,FString> EnStrings;
};
