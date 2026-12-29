#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SKTypesStage3.h"
#include "SKAudioEventComponent.generated.h"
/** Event audio Kalimantan: ambience berlapis + one-shot gameplay, dipetakan ke MetaSound/SoundCue di editor. */
UCLASS(ClassGroup=(SungaiKalimantan),meta=(BlueprintSpawnableComponent))
class SUNGAIKALIMANTAN_API USKAudioEventComponent:public UActorComponent{GENERATED_BODY() public:
 UPROPERTY(EditAnywhere,BlueprintReadWrite) TArray<FSKAudioEventRow> Events;
 DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnAudioEvent,ESKAudioEvent,Event,float,Volume);
 UPROPERTY(BlueprintAssignable) FOnAudioEvent OnAudioEvent;
 UFUNCTION(BlueprintCallable) void Emit(ESKAudioEvent Event);
 UFUNCTION(BlueprintCallable) void EmitForTool(ESKTool Tool,bool bSuccess);};
