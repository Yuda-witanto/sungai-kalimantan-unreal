#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"

#include "SKWorldExpansionComponent.generated.h"
/** Dunia multi-cabang: sungai utama, anak sungai, rawa, bakau, desa kedua. */
UCLASS(ClassGroup=(SungaiKalimantan),meta=(BlueprintSpawnableComponent))
class USKWorldExpansionComponent : public UActorComponent
{ GENERATED_BODY()
public:
 USKWorldExpansionComponent();

 UPROPERTY(EditAnywhere,BlueprintReadWrite) TArray<FName> Branches;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) FName SecondVillage;
 UFUNCTION(BlueprintCallable) FName BranchAt(FVector P) const;
 UFUNCTION(BlueprintCallable) float TravelMinutes(FName From,FName To) const;

};
