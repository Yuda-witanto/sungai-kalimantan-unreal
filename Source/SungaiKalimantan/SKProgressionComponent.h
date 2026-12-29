#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SKTypesStage3.h"
#include "SKProgressionComponent.generated.h"
/** Progresi nelayan: gelar, unlock alat/perahu/area. */
UCLASS(ClassGroup=(SungaiKalimantan),meta=(BlueprintSpawnableComponent))
class SUNGAIKALIMANTAN_API USKProgressionComponent:public UActorComponent{GENERATED_BODY() public:

 UPROPERTY(EditAnywhere,BlueprintReadWrite) TArray<FSKProgressionRow> Levels;
 UFUNCTION(BlueprintPure) FText TitleForLevel(int32 Level) const;
 UFUNCTION(BlueprintPure) float ToolBonus(ESKTool Tool,int32 Level) const;
};
