#include "SKFishingComponent.h"
#include "SKBubuTrap.h"
#include "SKInventoryComponent.h"
#include "GameFramework/Character.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"

USKFishingComponent::USKFishingComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
}

void USKFishingComponent::SetTool(ESKTool NewTool)
{
    if (State == EState::Idle) { CurrentTool = NewTool; }
}

void USKFishingComponent::RestoreToolForLoad(ESKTool NewTool)
{
    State = EState::Idle;
    StateTimer = 0.f;
    CurrentTool = NewTool;
}

FVector USKFishingComponent::AimPoint(float Distance) const
{
    const AActor* Owner = GetOwner();
    if (!Owner) { return FVector::ZeroVector; }
    FVector Forward = Owner->GetActorForwardVector();
    Forward.Z = 0.f;
    Forward.Normalize();
    return Owner->GetActorLocation() + Forward * Distance;
}

bool USKFishingComponent::IsWaterAt(const FVector& Point) const
{
    // Air sungai berada di Z <= 0 pada peta (lihat Docs/WORLD.md).
    // Validasi akhir memakai Water Body actor di level.
    FHitResult Hit;
    const FVector Start(Point.X, Point.Y, 400.f);
    const FVector End(Point.X, Point.Y, -400.f);
    FCollisionQueryParams Params;
    Params.AddIgnoredActor(GetOwner());
    if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_WorldStatic, Params))
    {
        return Hit.Location.Z < -40.f; // dasar sungai di bawah permukaan air
    }
    return false;
}

FSKCatchResult USKFishingComponent::RollCatch(UDataTable* Table, ESKTool Tool)
{
    FSKCatchResult Result;
    if (!Table) { return Result; }

    const TMap<FName, uint8*>& RowMap = Table->GetRowMap();
    float TotalWeight = 0.f;
    for (const auto& Pair : RowMap)
    {
        const FSKSpeciesRow* Row = reinterpret_cast<const FSKSpeciesRow*>(Pair.Value);
        TotalWeight += (Tool == ESKTool::Pancing) ? Row->RodWeight
                     : (Tool == ESKTool::Jala)    ? Row->NetWeight
                                                  : Row->TrapWeight;
    }
    float Roll = FMath::FRand() * TotalWeight;
    for (const auto& Pair : RowMap)
    {
        const FSKSpeciesRow* Row = reinterpret_cast<const FSKSpeciesRow*>(Pair.Value);
        Roll -= (Tool == ESKTool::Pancing) ? Row->RodWeight
              : (Tool == ESKTool::Jala)    ? Row->NetWeight
                                           : Row->TrapWeight;
        if (Roll <= 0.f)
        {
            Result.SpeciesId = Pair.Key;
            Result.DisplayName = Row->DisplayName;
            Result.Category = Row->Category;
            const float T = FMath::Pow(FMath::FRand(), 1.6f);
            Result.WeightKg = FMath::Lerp(Row->MinWeightKg, Row->MaxWeightKg, T);
            Result.ValueRupiah = FMath::RoundToInt(Result.WeightKg * Row->PricePerKg / 500.f) * 500;
            const float ToolWeight = (Tool == ESKTool::Pancing) ? Row->RodWeight
                                   : (Tool == ESKTool::Jala)    ? Row->NetWeight
                                                                : Row->TrapWeight;
            Result.bRare = ToolWeight <= 12.f;
            return Result;
        }
    }
    return Result;
}

void USKFishingComponent::PrimaryAction()
{
    switch (State)
    {
    case EState::Bite:
        State = EState::Reeling;
        ReelPosition = 0.f;
        ReelDirection = 1.f;
        ReelSpeed = 1.15f + PendingCatch.WeightKg * 0.22f + (PendingCatch.bRare ? 0.4f : 0.f);
        return;
    case EState::Reeling:
        FinishReeling();
        return;
    case EState::Idle:
        break;
    default:
        return;
    }

    // Angkat bubu matang terdekat bila ada.
    for (TWeakObjectPtr<ASKBubuTrap>& TrapPtr : ActiveTraps)
    {
        if (ASKBubuTrap* Trap = TrapPtr.Get())
        {
            if (Trap->bMature &&
                FVector::Dist(GetOwner()->GetActorLocation(), Trap->GetActorLocation()) < 1100.f)
            {
                TArray<FSKCatchResult> Loot = Trap->Collect(SpeciesTable);
                if (USKInventoryComponent* Inv =
                        GetOwner()->FindComponentByClass<USKInventoryComponent>())
                {
                    for (const FSKCatchResult& C : Loot) { Inv->AddCatch(C); }
                }
                OnCaught.Broadcast(Loot);
                // Salin dulu: TArray::Remove tidak boleh menerima referensi elemennya sendiri.
                const TWeakObjectPtr<ASKBubuTrap> Diangkat = TrapPtr;
                ActiveTraps.Remove(Diangkat);
                return;
            }
        }
    }

    const float Distance = (CurrentTool == ESKTool::Bubu) ? 550.f : 700.f;
    const FVector Target = AimPoint(Distance);
    if (!IsWaterAt(Target)) { return; } // HUD menampilkan petunjuk "hadap ke sungai"

    if (CurrentTool == ESKTool::Pancing)
    {
        State = EState::Casting;
        StateTimer = 0.6f;
    }
    else if (CurrentTool == ESKTool::Jala)
    {
        State = EState::Netting;
        StateTimer = 1.45f;
    }
    else if (CurrentTool == ESKTool::Bubu)
    {
        ActiveTraps.RemoveAll([](const TWeakObjectPtr<ASKBubuTrap>& P) { return !P.IsValid(); });
        if (ActiveTraps.Num() >= MaxTraps || !BubuTrapClass) { return; }
        FActorSpawnParameters Params;
        Params.Owner = GetOwner();
        ASKBubuTrap* Trap = GetWorld()->SpawnActor<ASKBubuTrap>(
            BubuTrapClass, FVector(Target.X, Target.Y, 0.f), FRotator::ZeroRotator, Params);
        if (Trap) { ActiveTraps.Add(Trap); }
    }
}

void USKFishingComponent::FinishReeling()
{
    State = EState::Idle;
    const bool bGreen = ReelPosition >= 0.42f && ReelPosition <= 0.58f;
    const bool bYellow = ReelPosition >= 0.30f && ReelPosition <= 0.70f;
    if (bGreen || (bYellow && FMath::FRand() < 0.55f))
    {
        if (USKInventoryComponent* Inv = GetOwner()->FindComponentByClass<USKInventoryComponent>())
        {
            Inv->AddCatch(PendingCatch);
        }
        TArray<FSKCatchResult> Loot; Loot.Add(PendingCatch);
        OnCaught.Broadcast(Loot);
    }
    else
    {
        OnEscaped.Broadcast(PendingCatch);
    }
}

void USKFishingComponent::TickComponent(float DeltaTime, ELevelTick TickType,
    FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    switch (State)
    {
    case EState::Casting:
        StateTimer -= DeltaTime;
        if (StateTimer <= 0.f)
        {
            State = EState::Waiting;
            StateTimer = FMath::RandRange(2.6f, 8.5f) / FMath::Max(ActivityFactor, 0.2f);
        }
        break;
    case EState::Waiting:
        StateTimer -= DeltaTime;
        if (StateTimer <= 0.f)
        {
            PendingCatch = RollCatch(SpeciesTable, ESKTool::Pancing);
            State = EState::Bite;
            StateTimer = 1.25f; // jendela reaksi pemain
            OnBite.Broadcast();
        }
        break;
    case EState::Bite:
        StateTimer -= DeltaTime;
        if (StateTimer <= 0.f)
        {
            State = EState::Idle;
            OnEscaped.Broadcast(PendingCatch);
        }
        break;
    case EState::Reeling:
        ReelPosition += ReelDirection * ReelSpeed * DeltaTime;
        if (ReelPosition > 1.f) { ReelPosition = 1.f; ReelDirection = -1.f; }
        if (ReelPosition < 0.f) { ReelPosition = 0.f; ReelDirection = 1.f; }
        break;
    case EState::Netting:
        StateTimer -= DeltaTime;
        if (StateTimer <= 0.f)
        {
            State = EState::Idle;
            TArray<FSKCatchResult> Loot;
            const int32 Count = FMath::RandRange(1, 4);
            USKInventoryComponent* Inv = GetOwner()->FindComponentByClass<USKInventoryComponent>();
            for (int32 i = 0; i < Count; ++i)
            {
                FSKCatchResult C = RollCatch(SpeciesTable, ESKTool::Jala);
                Loot.Add(C);
                if (Inv) { Inv->AddCatch(C); }
            }
            OnCaught.Broadcast(Loot);
        }
        break;
    default:
        break;
    }
}
