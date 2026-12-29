#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SKTypes.h"
#include "SKBubuTrap.generated.h"

class UStaticMeshComponent;

/** Perangkap bubu yang dipasang di air; matang setelah MatureSeconds, lalu bisa diangkat. */
UCLASS(Blueprintable)
class ASKBubuTrap : public AActor
{
    GENERATED_BODY()

public:
    ASKBubuTrap();

    virtual void Tick(float DeltaSeconds) override;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SungaiKalimantan")
    float MatureSeconds = 45.f;

    UPROPERTY(BlueprintReadOnly, Category = "SungaiKalimantan")
    bool bMature = false;

    /** Ambil isi bubu (1-3 tangkapan kategori udang/kepiting/ikan rawa). */
    UFUNCTION(BlueprintCallable, Category = "SungaiKalimantan")
    TArray<FSKCatchResult> Collect(UDataTable* SpeciesTable);

    DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnTrapMature);
    UPROPERTY(BlueprintAssignable, Category = "SungaiKalimantan")
    FOnTrapMature OnTrapMature;

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    TObjectPtr<UStaticMeshComponent> CageMesh;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    TObjectPtr<UStaticMeshComponent> BuoyMesh;

private:
    float Elapsed = 0.f;
};
