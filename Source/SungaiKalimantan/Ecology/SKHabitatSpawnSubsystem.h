#pragma once
#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "SKHabitatSpawnSubsystem.generated.h"

/** Kondisi habitat pada satu titik/waktu (input fungsi kecocokan). */
USTRUCT(BlueprintType)
struct FSKHabitatQuery
{
	GENERATED_BODY()
	UPROPERTY(BlueprintReadWrite) float DepthCm = 200.f;
	UPROPERTY(BlueprintReadWrite) float FlowCmPerSec = 30.f;
	/** 0 = terbuka, 1 = kanopi rapat di atas air. */
	UPROPERTY(BlueprintReadWrite) float CanopyCover01 = 0.5f;
	/** Jam lokal 0..24. */
	UPROPERTY(BlueprintReadWrite) float TimeOfDayHours = 7.f;
	/** 0 = kering, 1 = hujan lebat. */
	UPROPERTY(BlueprintReadWrite) float RainIntensity01 = 0.f;
	/** Jarak bertanda ke tepian (cm), dari medan arus. */
	UPROPERTY(BlueprintReadWrite) float DistanceToBankCm = -300.f;
};

/** Profil preferensi habitat satu spesies (sumber: Data/Ecology/fish_habitat.json). */
USTRUCT(BlueprintType)
struct FSKSpeciesHabitatProfile
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FName SpeciesId;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) float PreferredDepthCm = 200.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) float DepthToleranceCm = 180.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) float PreferredFlowCmPerSec = 30.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) float FlowToleranceCmPerSec = 35.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) float PreferredCanopy01 = 0.5f;
	/** Jam aktivitas puncak 0..24. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite) float PeakHour = 6.f;
	/** Bobot dasar relatif; arwana/tapah kecil = rare event. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite) float BaseWeight = 10.f;
	/** Bonus saat hujan 0..1 (baung/udang naik saat air keruh). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite) float RainBonus01 = 0.f;
};

/**
 * Ekologi probabilistik (ADR-0003): peluang spesies = bobot dasar x
 * kecocokan habitat (kedalaman, arus, kanopi, jam, hujan), BUKAN RNG datar.
 * Toman/gabus di akar tenang, baung di lubuk dalam, jelawat di arus,
 * kepiting bakau di tepian lumpur, arwana rare event.
 */
UCLASS()
class SUNGAIKALIMANTAN_API USKHabitatSpawnSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SungaiKalimantan|Ecology")
	TArray<FSKSpeciesHabitatProfile> Profiles;

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	/** Kecocokan 0..1 satu profil terhadap kondisi. Murni, untuk unit test. */
	static float Suitability(const FSKSpeciesHabitatProfile& P, const FSKHabitatQuery& Q);

	/** Bobot akhir semua profil (sejajar Profiles). */
	UFUNCTION(BlueprintCallable, Category = "SungaiKalimantan|Ecology")
	TArray<float> ComputeWeights(const FSKHabitatQuery& Query) const;

	/** Pilih spesies deterministik dari seed; NAME_None bila semua bobot 0. */
	UFUNCTION(BlueprintCallable, Category = "SungaiKalimantan|Ecology")
	FName PickSpecies(const FSKHabitatQuery& Query, int32 Seed) const;

	/** Query dari titik dunia: kedalaman/arus/d_bank dari medan sungai. */
	UFUNCTION(BlueprintCallable, Category = "SungaiKalimantan|Ecology")
	FSKHabitatQuery QueryAt(const FVector& WorldPointCm, float TimeOfDayHours,
		float RainIntensity01, float CanopyCover01) const;
};
