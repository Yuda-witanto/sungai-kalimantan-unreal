#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"

#include "SKToolShopUpgradeComponent.generated.h"
/** Toko alat, crafting lanjutan, upgrade pancing/jala/bubu/perahu. */
UCLASS(ClassGroup=(SungaiKalimantan),meta=(BlueprintSpawnableComponent))
class USKToolShopUpgradeComponent : public UActorComponent
{ GENERATED_BODY()
public:
 USKToolShopUpgradeComponent();

 UPROPERTY(BlueprintReadOnly) TMap<FName,int32> Levels;
 UFUNCTION(BlueprintCallable) int32 Price(FName Item) const;
 UFUNCTION(BlueprintCallable) bool Upgrade(FName Item,int32& Rupiah);

};
