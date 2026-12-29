#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SKTutorialComponent.generated.h"
UENUM(BlueprintType) enum class ESKTutorialStep:uint8{Move,LookRiver,Cast,WaitBite,HookAndReel,ThrowNet,PlaceBubu,CollectBubu,SellAtMarket,DriveKlotok,Done};
/** Tutorial kontekstual Android: maju hanya oleh aksi nyata pemain. */
UCLASS(ClassGroup=(SungaiKalimantan),meta=(BlueprintSpawnableComponent))
class SUNGAIKALIMANTAN_API USKTutorialComponent:public UActorComponent{
 GENERATED_BODY() public:
 UPROPERTY(BlueprintReadOnly) ESKTutorialStep Step=ESKTutorialStep::Move;
 UFUNCTION(BlueprintCallable) bool ReportAction(ESKTutorialStep Action);
 UFUNCTION(BlueprintCallable) void Skip();
 UFUNCTION(BlueprintPure) FText Prompt() const;
 UFUNCTION(BlueprintPure) float Progress01() const;
};
