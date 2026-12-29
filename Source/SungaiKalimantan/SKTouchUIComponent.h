#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SKTypesStage3.h"
#include "SKTouchUIComponent.generated.h"
/** UI sentuh Android: joystick virtual, tombol aksi/alat, konteks. */
UCLASS(ClassGroup=(SungaiKalimantan),meta=(BlueprintSpawnableComponent))
class SUNGAIKALIMANTAN_API USKTouchUIComponent:public UActorComponent{GENERATED_BODY() public:

 UPROPERTY(EditAnywhere,BlueprintReadWrite) float JoystickDeadZone=0.15f;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) float ButtonScale=1.f;
 UFUNCTION(BlueprintCallable) FVector2D NormalizeJoystick(FVector2D Raw) const;
 UFUNCTION(BlueprintCallable) FText ContextActionLabel(ESKTool Tool,bool bNearWater,bool bNearNPC) const;
};
