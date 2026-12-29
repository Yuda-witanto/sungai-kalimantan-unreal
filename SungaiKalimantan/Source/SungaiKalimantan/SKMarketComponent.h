#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SKTypesStage3.h"
#include "SKMarketComponent.generated.h"
/** Pasar/pengepul: harga harian, permintaan spesies, jual selektif. */
UCLASS(ClassGroup=(SungaiKalimantan),meta=(BlueprintSpawnableComponent))
class SUNGAIKALIMANTAN_API USKMarketComponent:public UActorComponent{GENERATED_BODY() public:

 UPROPERTY(EditAnywhere,BlueprintReadWrite) TMap<FName,float> DemandBySpecies;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) float BaseMultiplier=1.f;
 UFUNCTION(BlueprintCallable) int32 QuoteCatch(const FSKCatchResult& C) const;
 UFUNCTION(BlueprintCallable) void AdvanceMarket(float Random01);
};
