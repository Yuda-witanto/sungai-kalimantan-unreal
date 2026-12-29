#include "SKCraftingComponent.h"
#include "Dom/JsonObject.h"
#include "Dom/JsonValue.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"

USKCraftingComponent::USKCraftingComponent()
{
 PrimaryComponentTick.bCanEverTick=true;
}

void USKCraftingComponent::AddMaterial(ESKMaterial M,int32 C)
{
 if(C>0)Materials.FindOrAdd(M)=static_cast<int32>(FMath::Min<int64>(MAX_int32,
  static_cast<int64>(Materials.FindRef(M))+C));
}

bool USKCraftingComponent::CanCraft(const FSKRecipeRow& R,int32 L) const
{
 if(L<R.RequiredLevel||R.RequiredLevel<1||R.CraftSeconds<0||R.Ingredients.IsEmpty())return false;
 for(const TPair<ESKMaterial,int32>& P:R.Ingredients)
 {
  const int32* H=Materials.Find(P.Key);
  if(P.Value<=0||!H||*H<P.Value)return false;
 }
 return true;
}

bool USKCraftingComponent::Craft(const FSKRecipeRow& R,int32 L)
{
 if(!CanCraft(R,L))return false;
 for(const TPair<ESKMaterial,int32>& P:R.Ingredients)Materials[P.Key]-=P.Value;
 return true;
}

bool USKCraftingComponent::LoadRecipesJson(const FString& Json)
{
 TSharedPtr<FJsonValue> Root;
 const TArray<TSharedPtr<FJsonValue>>* Items=nullptr;
 if(!FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Json),Root)||!Root.IsValid()||
    !Root->TryGetArray(Items)||!Items||Items->IsEmpty())return false;
 TMap<FName,FSKCraftingRecipe> NewRecipes;
 for(const TSharedPtr<FJsonValue>& Value:*Items)
 {
  const TSharedPtr<FJsonObject> Item=Value.IsValid()?Value->AsObject():nullptr;
  const TSharedPtr<FJsonObject>* Output=nullptr;
  FString Id,Result;double Seconds=0,Level=0,Count=0;
  if(!Item.IsValid()||!Item->TryGetStringField(TEXT("id"),Id)||Id.TrimStartAndEnd().IsEmpty()||
     !Item->TryGetNumberField(TEXT("seconds"),Seconds)||!FMath::IsFinite(Seconds)||Seconds<=0||Seconds>86400||
     !Item->TryGetNumberField(TEXT("level"),Level)||!FMath::IsFinite(Level)||Level<1||Level>MAX_int32||
     FMath::FloorToDouble(Level)!=Level||!Item->TryGetObjectField(TEXT("output"),Output)||!Output||!Output->IsValid()||
     !Output->Get()->TryGetStringField(TEXT("item"),Result)||Result.TrimStartAndEnd().IsEmpty()||
     !Output->Get()->TryGetNumberField(TEXT("count"),Count)||!FMath::IsFinite(Count)||Count<1||Count>MAX_int32||
     FMath::FloorToDouble(Count)!=Count)return false;
  FSKCraftingRecipe Recipe;
  Recipe.Id=FName(*Id);Recipe.ResultItem=FName(*Result);
  Recipe.CraftSeconds=FMath::CeilToInt(Seconds);Recipe.RequiredLevel=static_cast<int32>(Level);
  Recipe.ResultCount=static_cast<int32>(Count);
  const TSharedPtr<FJsonObject>* Ingredients=nullptr;
  if(Recipe.Id.IsNone()||Recipe.ResultItem.IsNone()||NewRecipes.Contains(Recipe.Id)||
     !Item->TryGetObjectField(TEXT("ingredients"),Ingredients)||!Ingredients||!Ingredients->IsValid()||
     Ingredients->Get()->Values.IsEmpty())return false;
  for(const TPair<FString,TSharedPtr<FJsonValue>>& Ingredient:Ingredients->Get()->Values)
  {
   const int64 EnumValue=StaticEnum<ESKMaterial>()->GetValueByNameString(Ingredient.Key);
   const double Amount=Ingredient.Value.IsValid()?Ingredient.Value->AsNumber():0.0;
   if(EnumValue==INDEX_NONE||!FMath::IsFinite(Amount)||Amount<1||Amount>MAX_int32||
      FMath::FloorToDouble(Amount)!=Amount)return false;
   Recipe.Ingredients.Add(static_cast<ESKMaterial>(EnumValue),static_cast<int32>(Amount));
  }
  NewRecipes.Add(Recipe.Id,MoveTemp(Recipe));
 }
 Recipes=MoveTemp(NewRecipes);return true;
}

bool USKCraftingComponent::QueueRecipe(FName RecipeId,int32 PlayerLevel)
{
 const FSKCraftingRecipe* Recipe=Recipes.Find(RecipeId);
 if(!Recipe||PlayerLevel<Recipe->RequiredLevel||QueueLength()>=5)return false;
 for(const TPair<ESKMaterial,int32>& Ingredient:Recipe->Ingredients)
  if(Materials.FindRef(Ingredient.Key)<Ingredient.Value)return false;
 for(const TPair<ESKMaterial,int32>& Ingredient:Recipe->Ingredients)
  Materials[Ingredient.Key]-=Ingredient.Value;
 PendingRecipes.Add(RecipeId);
 StartNextRecipe();
 return true;
}

void USKCraftingComponent::StartNextRecipe()
{
 if(!ActiveRecipe.IsNone()||PendingRecipes.IsEmpty())return;
 ActiveRecipe=PendingRecipes[0];PendingRecipes.RemoveAt(0,1,EAllowShrinking::No);
 if(const FSKCraftingRecipe* Recipe=Recipes.Find(ActiveRecipe))CraftSecondsRemaining=Recipe->CraftSeconds;
 else {ActiveRecipe=NAME_None;CraftSecondsRemaining=0.f;}
}

void USKCraftingComponent::TickComponent(float DeltaTime,ELevelTick TickType,FActorComponentTickFunction* ThisTickFunction)
{
 Super::TickComponent(DeltaTime,TickType,ThisTickFunction);
 if(!FMath::IsFinite(DeltaTime)||DeltaTime<=0.f)return;
 float Remaining=DeltaTime;
 while(!ActiveRecipe.IsNone()&&Remaining>0.f)
 {
  const float Step=FMath::Min(Remaining,CraftSecondsRemaining);
  CraftSecondsRemaining-=Step;Remaining-=Step;
  if(CraftSecondsRemaining>0.f)break;
  if(const FSKCraftingRecipe* Recipe=Recipes.Find(ActiveRecipe))
   CraftedItems.FindOrAdd(Recipe->ResultItem)=static_cast<int32>(FMath::Min<int64>(MAX_int32,
    static_cast<int64>(CraftedItems.FindRef(Recipe->ResultItem))+Recipe->ResultCount));
  ActiveRecipe=NAME_None;StartNextRecipe();
 }
}

void USKCraftingComponent::CancelCrafting()
{
 if(!ActiveRecipe.IsNone())
  if(const FSKCraftingRecipe* Recipe=Recipes.Find(ActiveRecipe))
   for(const TPair<ESKMaterial,int32>& Ingredient:Recipe->Ingredients)AddMaterial(Ingredient.Key,Ingredient.Value);
 for(const FName Id:PendingRecipes)
  if(const FSKCraftingRecipe* Recipe=Recipes.Find(Id))
   for(const TPair<ESKMaterial,int32>& Ingredient:Recipe->Ingredients)AddMaterial(Ingredient.Key,Ingredient.Value);
 PendingRecipes.Reset();ActiveRecipe=NAME_None;CraftSecondsRemaining=0.f;
}

bool USKCraftingComponent::RestoreState(const TMap<ESKMaterial,int32>& InMaterials,
 const TMap<FName,int32>& InItems,const TArray<FName>& InQueue,FName InActiveRecipe,float InSecondsRemaining)
{
 if(InQueue.Num()>4||(!InActiveRecipe.IsNone()&&!Recipes.Contains(InActiveRecipe))||
    (InActiveRecipe.IsNone()&&InSecondsRemaining!=0.f)||!FMath::IsFinite(InSecondsRemaining)||InSecondsRemaining<0.f)
  return false;
 for(const TPair<ESKMaterial,int32>& Entry:InMaterials)if(Entry.Value<0)return false;
 for(const TPair<FName,int32>& Entry:InItems)if(Entry.Key.IsNone()||Entry.Value<0)return false;
 for(FName Id:InQueue)if(!Recipes.Contains(Id))return false;
 if(!InActiveRecipe.IsNone()&&InSecondsRemaining>Recipes.FindChecked(InActiveRecipe).CraftSeconds)return false;
 Materials=InMaterials;CraftedItems=InItems;PendingRecipes=InQueue;
 ActiveRecipe=InActiveRecipe;CraftSecondsRemaining=InSecondsRemaining;
 return true;
}

void USKCraftingComponent::ExportState(TMap<ESKMaterial,int32>& OutMaterials,TMap<FName,int32>& OutItems,
 TArray<FName>& OutQueue,FName& OutActiveRecipe,float& OutSecondsRemaining) const
{
 OutMaterials=Materials;OutItems=CraftedItems;OutQueue=PendingRecipes;
 OutActiveRecipe=ActiveRecipe;OutSecondsRemaining=CraftSecondsRemaining;
}
