#include "SKFishingComponent.h"
#include "SKBubuTrap.h"
#include "SKInventoryComponent.h"
#include "SKCharacterStatsComponent.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"

USKFishingComponent::USKFishingComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
}

void USKFishingComponent::SetTool(ESKTool NewTool)
{
    if (State == EState::Idle) { CurrentTool = NewTool; }
}

bool USKFishingComponent::ConsumeOwnerStamina(float Amount) const
{
    AActor* Owner = GetOwner();
    USKCharacterStatsComponent* CharacterStats = Owner
        ? Owner->FindComponentByClass<USKCharacterStatsComponent>()
        : nullptr;
    return !CharacterStats || CharacterStats->ConsumeStamina(Amount);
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
    if (!Table)
    {
        UE_LOG(LogTemp, Warning, TEXT("Cannot roll a catch without a species table."));
        return Result;
    }

    struct FWeightedSpecies
    {
        FName SpeciesId;
        const FSKSpeciesRow* Row = nullptr;
        double Weight = 0.0;
    };

    const TMap<FName, uint8*>& RowMap = Table->GetRowMap();
    TArray<FWeightedSpecies> Candidates;
    double TotalWeight = 0.0;
    for (const auto& Pair : RowMap)
    {
        const FSKSpeciesRow* Row = reinterpret_cast<const FSKSpeciesRow*>(Pair.Value);
        if (!Row || !FMath::IsFinite(Row->MinWeightKg) ||
            !FMath::IsFinite(Row->MaxWeightKg) || Row->MinWeightKg <= 0.f ||
            Row->MaxWeightKg < Row->MinWeightKg || Row->PricePerKg < 0)
        {
            continue;
        }

        const float ToolWeight = (Tool == ESKTool::Pancing) ? Row->RodWeight
                               : (Tool == ESKTool::Jala)    ? Row->NetWeight
                                                            : Row->TrapWeight;
        if (!FMath::IsFinite(ToolWeight) || ToolWeight <= 0.f)
        {
            continue;
        }

        Candidates.Add({Pair.Key, Row, static_cast<double>(ToolWeight)});
        TotalWeight += static_cast<double>(ToolWeight);
    }

    if (Candidates.IsEmpty() || !FMath::IsFinite(TotalWeight) || TotalWeight <= 0.0)
    {
        UE_LOG(LogTemp, Warning, TEXT("Species table has no valid catch weights for tool %d."),
            static_cast<int32>(Tool));
        return Result;
    }

    const double Roll = static_cast<double>(FMath::FRand()) * TotalWeight;
    double AccumulatedWeight = 0.0;
    const FWeightedSpecies* Selected = nullptr;
    for (const FWeightedSpecies& Candidate : Candidates)
    {
        AccumulatedWeight += Candidate.Weight;
        if (Roll < AccumulatedWeight)
        {
            Selected = &Candidate;
            break;
        }
    }
    if (!Selected)
    {
        Selected = &Candidates.Last();
    }

    const FSKSpeciesRow& Row = *Selected->Row;
    Result.SpeciesId = Selected->SpeciesId;
    Result.DisplayName = Row.DisplayName;
    Result.Category = Row.Category;
    const float T = FMath::Pow(FMath::FRand(), 1.6f);
    Result.WeightKg = FMath::Lerp(Row.MinWeightKg, Row.MaxWeightKg, T);
    const double ValueIn500RupiahUnits =
        static_cast<double>(Result.WeightKg) * Row.PricePerKg / 500.0;
    const int32 RoundedUnits = FMath::RoundToInt(FMath::Clamp(
        ValueIn500RupiahUnits, 0.0, static_cast<double>(MAX_int32 / 500)));
    Result.ValueRupiah = RoundedUnits * 500;
    const float ToolWeight = static_cast<float>(Selected->Weight);
    Result.bRare = ToolWeight <= 12.f;
    return Result;
}

void USKFishingComponent::PrimaryAction()
{
    switch (State)
    {
    case EState::Bite:
        if (!ConsumeOwnerStamina(ReelStaminaCost))
        {
            State = EState::Idle;
            OnEscaped.Broadcast(PendingCatch);
            return;
        }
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
                USKInventoryComponent* Inv =
                    GetOwner()->FindComponentByClass<USKInventoryComponent>();
                if (!Inv)
                {
                    UE_LOG(LogTemp, Error, TEXT("Cannot collect a bubu: player has no inventory component."));
                    return;
                }
                TArray<FSKCatchResult> Loot = Trap->Collect(SpeciesTable);
                if (Loot.IsEmpty()) { return; }
                if (!Inv->AddCatches(Loot)) { return; }
                Trap->MarkCollected();
                OnCaught.Broadcast(Loot);
                ActiveTraps.Remove(TrapPtr);
                return;
            }
        }
    }

    const float Distance = (CurrentTool == ESKTool::Bubu) ? 550.f : 700.f;
    const FVector Target = AimPoint(Distance);
    if (!IsWaterAt(Target)) { return; } // HUD menampilkan petunjuk "hadap ke sungai"

    if (CurrentTool == ESKTool::Pancing)
    {
        if (!ConsumeOwnerStamina(RodActionStaminaCost)) { return; }
        State = EState::Casting;
        StateTimer = 0.6f;
    }
    else if (CurrentTool == ESKTool::Jala)
    {
        if (!ConsumeOwnerStamina(NetActionStaminaCost)) { return; }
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
        if (Trap)
        {
            if (!ConsumeOwnerStamina(TrapPlacementStaminaCost))
            {
                Trap->Destroy();
                return;
            }
            ActiveTraps.Add(Trap);
        }
    }
}

void USKFishingComponent::FinishReeling()
{
    State = EState::Idle;
    const bool bGreen = ReelPosition >= 0.42f && ReelPosition <= 0.58f;
    const bool bYellow = ReelPosition >= 0.30f && ReelPosition <= 0.70f;
    if (bGreen || (bYellow && FMath::FRand() < 0.55f))
    {
        AActor* Owner = GetOwner();
        USKInventoryComponent* Inv = Owner
            ? Owner->FindComponentByClass<USKInventoryComponent>()
            : nullptr;
        if (!Inv)
        {
            UE_LOG(LogTemp, Error, TEXT("Cannot store a catch: player has no inventory component."));
            return;
        }
        if (!Inv->AddCatch(PendingCatch)) { return; }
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
            if (PendingCatch.SpeciesId.IsNone())
            {
                State = EState::Idle;
                break;
            }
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
            AActor* Owner = GetOwner();
            USKInventoryComponent* Inv = Owner
                ? Owner->FindComponentByClass<USKInventoryComponent>()
                : nullptr;
            if (!Inv)
            {
                UE_LOG(LogTemp, Error, TEXT("Cannot net fish: player has no inventory component."));
                break;
            }
            const int32 Count = FMath::RandRange(1, 4);
            for (int32 i = 0; i < Count; ++i)
            {
                FSKCatchResult C = RollCatch(SpeciesTable, ESKTool::Jala);
                if (C.SpeciesId.IsNone()) { continue; }
                if (!Inv->AddCatch(C)) { break; }
                Loot.Add(C);
            }
            if (!Loot.IsEmpty())
            {
                OnCaught.Broadcast(Loot);
            }
        }
        break;
    default:
        break;
    }
}
