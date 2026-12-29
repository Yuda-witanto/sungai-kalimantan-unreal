#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SKTypesStage3.h"
#include "SKCraftingComponent.generated.h"
/** Crafting alat: bubu rotan, jala, pancing, umpan. */
UCLASS(ClassGroup=(SungaiKalimantan),meta=(BlueprintSpawnableComponent))
class SUNGAIKALIMANTAN_API USKCraftingComponent:public UActorComponent{GENERATED_BODY() public:

 UPROPERTY(EditAnywhere,BlueprintReadWrite) TMap<ESKMaterial,int32> Materials;
 UFUNCTION(BlueprintCallable) void AddMaterial(ESKMaterial M,int32 Count);
 UFUNCTION(BlueprintPure) bool CanCraft(const FSKRecipeRow& R,int32 PlayerLevel) const;
 UFUNCTION(BlueprintCallable) bool Craft(const FSKRecipeRow& R,int32 PlayerLevel);
};
