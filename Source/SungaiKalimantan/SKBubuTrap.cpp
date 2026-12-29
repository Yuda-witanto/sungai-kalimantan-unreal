#include "SKBubuTrap.h"
#include "SKFishingComponent.h"
#include "Components/StaticMeshComponent.h"

ASKBubuTrap::ASKBubuTrap()
{
    PrimaryActorTick.bCanEverTick = true;
    CageMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Cage"));
    RootComponent = CageMesh;
    BuoyMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Buoy"));
    BuoyMesh->SetupAttachment(RootComponent);
    // Mesh diisi di Blueprint turunan BP_BubuTrap (anyaman bambu + pelampung oranye + bendera).
}

void ASKBubuTrap::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (bMature) { return; }
    Elapsed += DeltaSeconds;
    if (Elapsed >= MatureSeconds)
    {
        bMature = true;
        OnTrapMature.Broadcast();
    }
}

TArray<FSKCatchResult> ASKBubuTrap::Collect(UDataTable* SpeciesTable)
{
    TArray<FSKCatchResult> Results;
    if (!bMature) { return Results; }
    const int32 Count = FMath::RandRange(1, 3);
    for (int32 i = 0; i < Count; ++i)
    {
        Results.Add(USKFishingComponent::RollCatch(SpeciesTable, ESKTool::Bubu));
    }
    Destroy();
    return Results;
}
