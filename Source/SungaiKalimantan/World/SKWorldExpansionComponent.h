#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"

#include "SKWorldExpansionComponent.generated.h"

USTRUCT(BlueprintType)
struct FSKWorldBranchRegion
{
 GENERATED_BODY()
 UPROPERTY(EditAnywhere,BlueprintReadWrite) FName Id;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) FVector2D MinCm=FVector2D::ZeroVector;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) FVector2D MaxCm=FVector2D::ZeroVector;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) bool bBoundX=false;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) bool bBoundY=false;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) float TravelMinutesFromMain=18.f;
};

/** Dunia multi-cabang: sungai utama, anak sungai, rawa, bakau, desa kedua. */
UCLASS(ClassGroup=(SungaiKalimantan),meta=(BlueprintSpawnableComponent))
class USKWorldExpansionComponent : public UActorComponent
{ GENERATED_BODY()
public:
 USKWorldExpansionComponent();
 virtual void BeginPlay() override;

 UPROPERTY(EditAnywhere,BlueprintReadWrite) TArray<FName> Branches;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) TArray<FSKWorldBranchRegion> BranchRegions;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) FName SecondVillage;
 UFUNCTION(BlueprintCallable) FName BranchAt(FVector P) const;
 UFUNCTION(BlueprintCallable) float TravelMinutes(FName From,FName To) const;
 bool LoadRegionsJson(const FString& Json);

private:
 bool Contains(const FSKWorldBranchRegion& Region,const FVector& P) const;
};
