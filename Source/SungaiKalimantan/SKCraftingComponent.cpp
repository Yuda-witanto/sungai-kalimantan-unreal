#include "SKCraftingComponent.h"

void USKCraftingComponent::AddMaterial(ESKMaterial M,int32 C){Materials.FindOrAdd(M)+=FMath::Max(0,C);}
bool USKCraftingComponent::CanCraft(const FSKRecipeRow& R,int32 L) const{if(L<R.RequiredLevel)return false;for(auto& P:R.Ingredients){const int32* H=Materials.Find(P.Key);if(!H||*H<P.Value)return false;}return true;}
bool USKCraftingComponent::Craft(const FSKRecipeRow& R,int32 L){if(!CanCraft(R,L))return false;for(auto& P:R.Ingredients)Materials[P.Key]-=P.Value;return true;}
