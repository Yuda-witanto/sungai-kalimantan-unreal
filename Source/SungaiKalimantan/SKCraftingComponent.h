#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SKTypesStage3.h"
#include "SKCraftingComponent.generated.h"
class USKInventoryComponent;

USTRUCT(BlueprintType)
struct FSKCraftingRecipe
{
 GENERATED_BODY()
 UPROPERTY(BlueprintReadOnly) FName Id;
 UPROPERTY(BlueprintReadOnly) FName ResultItem;
 UPROPERTY(BlueprintReadOnly) int32 ResultCount=0;
 UPROPERTY(BlueprintReadOnly) int32 CraftSeconds=0;
 UPROPERTY(BlueprintReadOnly) int32 RequiredLevel=1;
 UPROPERTY(BlueprintReadOnly) TMap<ESKMaterial,int32> Ingredients;
};

/** Crafting alat: bubu rotan, jala, pancing, umpan. */
UCLASS(ClassGroup=(SungaiKalimantan),meta=(BlueprintSpawnableComponent))
class SUNGAIKALIMANTAN_API USKCraftingComponent:public UActorComponent{GENERATED_BODY() public:

 USKCraftingComponent();
 virtual void TickComponent(float DeltaTime,ELevelTick TickType,FActorComponentTickFunction* ThisTickFunction) override;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) TMap<ESKMaterial,int32> Materials;
 UPROPERTY(BlueprintReadOnly) TMap<FName,int32> CraftedItems;
 UPROPERTY(BlueprintReadOnly) TArray<FName> PendingRecipes;
 UPROPERTY(BlueprintReadOnly) FName ActiveRecipe;
 UPROPERTY(BlueprintReadOnly) float CraftSecondsRemaining=0.f;
 UPROPERTY(BlueprintReadOnly) TMap<FName,FSKCraftingRecipe> Recipes;
 UFUNCTION(BlueprintCallable) void AddMaterial(ESKMaterial M,int32 Count);
 UFUNCTION(BlueprintPure) bool CanCraft(const FSKRecipeRow& R,int32 PlayerLevel) const;
 UFUNCTION(BlueprintCallable) bool Craft(const FSKRecipeRow& R,int32 PlayerLevel);
 UFUNCTION(BlueprintCallable) bool LoadRecipesJson(const FString& Json);
 UFUNCTION(BlueprintCallable) bool QueueRecipe(FName RecipeId,int32 PlayerLevel);
 UFUNCTION(BlueprintCallable) void CancelCrafting();
 UFUNCTION(BlueprintPure) int32 QueueLength() const { return PendingRecipes.Num()+(ActiveRecipe.IsNone()?0:1); }
 UFUNCTION(BlueprintPure) int32 ItemCount(FName Item) const;
 UFUNCTION(BlueprintCallable) bool ConsumeItem(FName Item,int32 Count);
 UFUNCTION(BlueprintCallable) bool ImportMaterialGoods(USKInventoryComponent* Inventory,FName MaterialId,int32 Count);
 bool RestoreState(const TMap<ESKMaterial,int32>& InMaterials,const TMap<FName,int32>& InItems,
  const TArray<FName>& InQueue,FName InActiveRecipe,float InSecondsRemaining);
 bool CanRestoreState(const TMap<ESKMaterial,int32>& InMaterials,const TMap<FName,int32>& InItems,
  const TArray<FName>& InQueue,FName InActiveRecipe,float InSecondsRemaining) const;
 void ExportState(TMap<ESKMaterial,int32>& OutMaterials,TMap<FName,int32>& OutItems,
  TArray<FName>& OutQueue,FName& OutActiveRecipe,float& OutSecondsRemaining) const;
private:
 void StartNextRecipe();
};
