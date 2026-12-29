#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "SKTypes.generated.h"

/** Kategori hasil tangkapan sungai Kalimantan. */
UENUM(BlueprintType)
enum class ESKCatchCategory : uint8
{
    Ikan,
    Udang,
    Kepiting
};

/** Alat tangkap yang bisa dipilih pemain. */
UENUM(BlueprintType)
enum class ESKTool : uint8
{
    Pancing,
    Jala,
    Bubu
};

/** Satu baris data spesies (isi dari Content/Data/DT_Species, sumber: species.json). */
USTRUCT(BlueprintType)
struct FSKSpeciesRow : public FTableRowBase
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite) FText DisplayName;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) ESKCatchCategory Category = ESKCatchCategory::Ikan;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) float MinWeightKg = 0.1f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) float MaxWeightKg = 1.0f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 PricePerKg = 50000;
    /** Bobot peluang relatif saat alat yang cocok dipakai. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite) float RodWeight = 0.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) float NetWeight = 0.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) float TrapWeight = 0.f;
};

/** Hasil satu tangkapan yang masuk inventaris. */
USTRUCT(BlueprintType)
struct FSKCatchResult
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, SaveGame) FName SpeciesId;
    UPROPERTY(BlueprintReadOnly, SaveGame) FText DisplayName;
    UPROPERTY(BlueprintReadOnly, SaveGame) ESKCatchCategory Category = ESKCatchCategory::Ikan;
    UPROPERTY(BlueprintReadOnly, SaveGame) float WeightKg = 0.f;
    UPROPERTY(BlueprintReadOnly, SaveGame) int32 ValueRupiah = 0;
    UPROPERTY(BlueprintReadOnly, SaveGame) bool bRare = false;
};
