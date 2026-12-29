#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SKProceduralWorldBuilder.generated.h"

class UInstancedStaticMeshComponent;

/**
 * Tahap 4 — dunia prosedural runtime.
 * Membangun sungai, tepian, dermaga, rumah lanting, hutan bakau/pohon,
 * dan perahu klotok placeholder dari basic shapes + InstancedStaticMesh
 * (1 draw call per grup bentuk/warna) agar vertical slice bisa dimainkan
 * di Android sebelum aset final (mesh PBR) diimpor di editor.
 * Geometri ini PLACEHOLDER: ganti mesh ISM dengan aset final, layout tetap.
 */
UCLASS()
class SUNGAIKALIMANTAN_API ASKProceduralWorldBuilder : public AActor
{
	GENERATED_BODY()
public:
	ASKProceduralWorldBuilder();

	/** Seed deterministik: layout sama di semua perangkat. */
	UPROPERTY(EditAnywhere, Category = "SungaiKalimantan|World")
	int32 WorldSeed = 20261230;

	/** Panjang segmen sungai (cm) dan setengah lebar sungai (cm). */
	UPROPERTY(EditAnywhere, Category = "SungaiKalimantan|World")
	float RiverHalfWidthCm = 1000.f;

	UPROPERTY(EditAnywhere, Category = "SungaiKalimantan|World")
	int32 TreeCount = 900;

	/** Jarak cull instans vegetasi (cm) — optimasi Android. */
	UPROPERTY(EditAnywhere, Category = "SungaiKalimantan|World")
	float VegetationCullDistanceCm = 12000.f;

	/** Titik tengah sungai (cm), mengikuti Content/Data/world_layout.json. */
	static TArray<FVector> RiverCenterline();

	/** True bila titik berada di atas air sungai (untuk mancing/jala/bubu). */
	UFUNCTION(BlueprintCallable, Category = "SungaiKalimantan|World")
	static bool IsPointInRiver(const FVector& WorldPoint, float ExtraMarginCm = 0.f);

protected:
	virtual void BeginPlay() override;

private:
	UInstancedStaticMeshComponent* MakeGroup(const FName& Name, const TCHAR* MeshPath,
		const FLinearColor& Color, bool bCastShadow, float CullDistanceCm);
	void AddBox(UInstancedStaticMeshComponent* Group, const FVector& Center,
		const FVector& SizeCm, float YawDeg = 0.f);
	void BuildRiverAndBanks();
	void BuildDockAndHouses();
	void BuildVegetation();
	void BuildBoatsAndProps();

	UPROPERTY() TObjectPtr<UInstancedStaticMeshComponent> WaterGroup;
	UPROPERTY() TObjectPtr<UInstancedStaticMeshComponent> BankGroup;
	UPROPERTY() TObjectPtr<UInstancedStaticMeshComponent> WoodGroup;
	UPROPERTY() TObjectPtr<UInstancedStaticMeshComponent> RoofGroup;
	UPROPERTY() TObjectPtr<UInstancedStaticMeshComponent> TrunkGroup;
	UPROPERTY() TObjectPtr<UInstancedStaticMeshComponent> CanopyGroup;
	UPROPERTY() TObjectPtr<UInstancedStaticMeshComponent> MangroveGroup;
	FRandomStream Rng;
};
