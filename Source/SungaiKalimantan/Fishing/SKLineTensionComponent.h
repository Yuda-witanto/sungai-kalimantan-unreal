#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SKLineTensionComponent.generated.h"

/**
 * Fisika senar pancing (ADR-0003): pegas teredam (damped Hooke) antara
 * ujung joran dan ikan, melawan tarikan ikan + hanyut arus.
 * Umpan/kail berelaksasi menuju kecepatan arus setempat.
 * Satuan SI (m, N, kg); posisi dunia cm dikonversi di batas fungsi.
 */
UCLASS(ClassGroup = (SungaiKalimantan), meta = (BlueprintSpawnableComponent))
class SUNGAIKALIMANTAN_API USKLineTensionComponent : public UActorComponent
{
	GENERATED_BODY()
public:
	/** Panjang senar bebas saat ini (m), diubah reel. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SungaiKalimantan|Fishing")
	float LineLengthM = 12.f;
	/** Kekakuan senar efektif (N/m). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SungaiKalimantan|Fishing")
	float SpringKNPerM = 55.f;
	/** Redaman senar (N per m/s). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SungaiKalimantan|Fishing")
	float DampingNPerMPerSec = 6.f;
	/** Batas putus senar (N). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SungaiKalimantan|Fishing")
	float MaxTensionN = 90.f;
	/** Massa efektif ikan+umpan (kg). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SungaiKalimantan|Fishing")
	float FishMassKg = 1.5f;

	UPROPERTY(BlueprintReadOnly, Category = "SungaiKalimantan|Fishing")
	float TensionN = 0.f;
	UPROPERTY(BlueprintReadOnly, Category = "SungaiKalimantan|Fishing")
	bool bLineBroken = false;
	/** Kecepatan umpan dunia (cm/s), hanyut mengikuti arus. */
	UPROPERTY(BlueprintReadOnly, Category = "SungaiKalimantan|Fishing")
	FVector BaitVelocityCmPerSec = FVector::ZeroVector;

	UFUNCTION(BlueprintCallable, Category = "SungaiKalimantan|Fishing")
	void ResetLine(float NewLengthM);

	/**
	 * Satu langkah simulasi. FishPullN = gaya tarik ikan menjauhi joran.
	 * Mengembalikan tegangan (N); bLineBroken true bila melewati batas.
	 */
	UFUNCTION(BlueprintCallable, Category = "SungaiKalimantan|Fishing")
	float SimulateStep(float DeltaSeconds, const FVector& RodTipCm,
		const FVector& FishCm, float FishPullN, const FVector& FlowCmPerSec);

	/** Tegangan pegas teredam murni — untuk unit test. */
	static float SpringTensionN(float StretchM, float StretchRateMPerSec,
		float K, float Damping);
private:
	float PrevStretchM = 0.f;
};
