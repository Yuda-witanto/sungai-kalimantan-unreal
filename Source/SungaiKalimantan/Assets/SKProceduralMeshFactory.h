#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SKProceduralMeshFactory.generated.h"
class UProceduralMeshComponent;
class UMaterialInterface;
/** Tahap 8: mesh prosedural runtime (pohon/nipah/rumah lanting/klotok/bubu)
 *  dengan vertex color material; placeholder berkualitas terarah sebelum
 *  aset PBR final, tanpa .uasset biner. */
UENUM(BlueprintType) enum class ESKProceduralAsset : uint8 { Meranti, Nipah, RumahLanting, Klotok, Bubu, BatuSungai };
UCLASS(ClassGroup=(SungaiKalimantan), meta=(BlueprintSpawnableComponent))
class SUNGAIKALIMANTAN_API USKProceduralMeshFactory : public UActorComponent
{
 GENERATED_BODY()
public:
 USKProceduralMeshFactory();
 UPROPERTY(EditAnywhere,BlueprintReadWrite) TObjectPtr<UMaterialInterface> VertexColorMaterial;
 UFUNCTION(BlueprintCallable) UProceduralMeshComponent* BuildAsset(ESKProceduralAsset Kind, const FTransform& Transform, int32 Seed=20261230);
 UFUNCTION(BlueprintPure) static int32 EstimatedTriangles(ESKProceduralAsset Kind);
private:
 void AddBox(TArray<FVector>& V,TArray<int32>& T,TArray<FVector>& N,TArray<FVector2D>& UV,TArray<FColor>& C,
   const FVector& Center,const FVector& Extent,const FColor& Color,float YawDeg=0.f);
 void AddCone(TArray<FVector>& V,TArray<int32>& T,TArray<FVector>& N,TArray<FVector2D>& UV,TArray<FColor>& C,
   const FVector& Base,float Radius,float Height,int32 Sides,const FColor& Color);
};
