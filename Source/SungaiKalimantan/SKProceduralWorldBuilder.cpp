#include "SKProceduralWorldBuilder.h"
#include "Components/HierarchicalInstancedStaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "System/SKRuntimeDataSubsystem.h"
#include "Engine/GameInstance.h"
#include "GameFramework/PlayerController.h"
#include "SKPlayerCharacter.h"
#include "World/SKSeasonWeatherComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "Dom/JsonObject.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"

ASKProceduralWorldBuilder::ASKProceduralWorldBuilder()
{
	PrimaryActorTick.bCanEverTick = false;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
}

TArray<FVector> ASKProceduralWorldBuilder::RiverCenterline()
{
	// Sampel world_layout.json (meter, x=timur, z=selatan) -> cm Unreal
	// (X=selatan*100, Y=timur*100, Z=0). Diambil tiap ~30 m.
	static const float Pts[][2] = {
		{-4.94f,-190.f},{-8.5f,-130.f},{-16.84f,-100.f},{-20.38f,-80.f},
		{-15.99f,-50.f},{-2.48f,-20.f},{5.78f,0.f},{10.02f,20.f},
		{10.28f,40.f},{8.88f,70.f},{12.21f,100.f},{16.09f,120.f},
		{16.78f,150.f},{6.39f,180.f},{1.35f,190.f}
	};
	TArray<FVector> Out;
	for (const auto& P : Pts) { Out.Add(FVector(P[1] * 100.f, P[0] * 100.f, 0.f)); }
	return Out;
}

bool ASKProceduralWorldBuilder::IsPointInRiver(const FVector& WorldPoint, float ExtraMarginCm)
{
	const TArray<FVector> Line = RiverCenterline();
	const float Limit = 1000.f + ExtraMarginCm;
	for (int32 i = 0; i + 1 < Line.Num(); ++i)
	{
		const FVector Closest = FMath::ClosestPointOnSegment(WorldPoint, Line[i], Line[i + 1]);
		if (FVector::Dist2D(WorldPoint, Closest) <= Limit) { return true; }
	}
	return false;
}

UHierarchicalInstancedStaticMeshComponent* ASKProceduralWorldBuilder::MakeGroup(const FName& Name,
	const TCHAR* MeshPath, const FLinearColor& Color, bool bCastShadow, float CullDistanceCm, bool bCollision)
{
	UHierarchicalInstancedStaticMeshComponent* Group =
		NewObject<UHierarchicalInstancedStaticMeshComponent>(this, Name);
	AddInstanceComponent(Group);
	Group->SetupAttachment(RootComponent);
	if (UStaticMesh* Mesh = LoadObject<UStaticMesh>(nullptr, MeshPath))
	{
		Group->SetStaticMesh(Mesh);
	}
	// Material dasar engine; parameter "Color" dipakai bila tersedia.
	if (UMaterialInterface* Base = LoadObject<UMaterialInterface>(
			nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial")))
	{
		UMaterialInstanceDynamic* MID = UMaterialInstanceDynamic::Create(Base, this);
		MID->SetVectorParameterValue(TEXT("Color"), Color);
		Group->SetMaterial(0, MID);
	}
	Group->SetCastShadow(bCastShadow);
	Group->SetCullDistance(CullDistanceCm);
	Group->SetCollisionEnabled(bCollision ? ECollisionEnabled::QueryAndPhysics : ECollisionEnabled::NoCollision);
	Group->RegisterComponent();
	return Group;
}

FLinearColor ASKProceduralWorldBuilder::MaterialColor(const TCHAR* Key, const FLinearColor& Fallback,
	const TCHAR* Region) const
{
	const UGameInstance* GameInstance = GetGameInstance();
	const USKRuntimeDataSubsystem* RuntimeData = GameInstance
		? GameInstance->GetSubsystem<USKRuntimeDataSubsystem>() : nullptr;
	FString Json;
	TSharedPtr<FJsonObject> Root;
	const TSharedPtr<FJsonObject>* Materials = nullptr;
	const TSharedPtr<FJsonObject>* Entry = nullptr;
	const TArray<TSharedPtr<FJsonValue>>* Components = nullptr;
	if (!RuntimeData || !RuntimeData->GetDocument(TEXT("visuals"), Json) ||
		!FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Json), Root) || !Root.IsValid() ||
		!Root->TryGetObjectField(TEXT("materials"), Materials) || !Materials || !Materials->IsValid() ||
		!Materials->Get()->TryGetObjectField(Key, Entry) || !Entry || !Entry->IsValid() ||
		!Entry->Get()->TryGetArrayField(TEXT("color"), Components) || !Components || Components->Num() != 3)
	{
		return Fallback;
	}
	auto ReadColor = [](const TArray<TSharedPtr<FJsonValue>>* Values, FLinearColor& OutColor)
	{
		if (!Values || Values->Num() != 3)
		{
			return false;
		}
		double RGB[3];
		for (int32 Index = 0; Index < 3; ++Index)
		{
			if (!(*Values)[Index].IsValid() || !(*Values)[Index]->TryGetNumber(RGB[Index]) ||
				!FMath::IsFinite(RGB[Index]) || RGB[Index] < 0.0 || RGB[Index] > 1.0)
			{
				return false;
			}
		}
		OutColor = FLinearColor((float)RGB[0], (float)RGB[1], (float)RGB[2]);
		return true;
	};
	FLinearColor Color;
	if (!ReadColor(Components, Color))
	{
		return Fallback;
	}
	const bool bWater = FCString::Stricmp(Key, TEXT("water")) == 0;
	const bool bFoliage = FCString::Stricmp(Key, TEXT("foliage")) == 0;
	if (Region)
	{
		const TSharedPtr<FJsonObject>* Regions = nullptr;
		const TSharedPtr<FJsonObject>* RegionPalette = nullptr;
		const TCHAR* TintKey = bWater ? TEXT("water_tint") : TEXT("foliage_tint");
		const TArray<TSharedPtr<FJsonValue>>* TintValues = nullptr;
		FLinearColor Tint;
		if (Root->TryGetObjectField(TEXT("region_palettes"), Regions) && Regions && Regions->IsValid() &&
			Regions->Get()->TryGetObjectField(Region, RegionPalette) && RegionPalette && RegionPalette->IsValid() &&
			RegionPalette->Get()->TryGetArrayField(TintKey, TintValues) && ReadColor(TintValues, Tint))
		{
			Color *= Tint;
		}
	}
	if (bWater || bFoliage)
	{
		const TSharedPtr<FJsonObject>* Seasons = nullptr;
		const TSharedPtr<FJsonObject>* SeasonPalette = nullptr;
		const TArray<TSharedPtr<FJsonValue>>* SeasonValues = nullptr;
		FLinearColor SeasonTint;
		const TCHAR* SeasonKey = bWater ? TEXT("water") : TEXT("foliage");
		if (Root->TryGetObjectField(TEXT("season_tints"), Seasons) && Seasons && Seasons->IsValid() &&
			Seasons->Get()->TryGetObjectField(*VisualSeason.ToString(), SeasonPalette) &&
			SeasonPalette && SeasonPalette->IsValid() &&
			SeasonPalette->Get()->TryGetArrayField(SeasonKey, SeasonValues) && ReadColor(SeasonValues, SeasonTint))
		{
			Color *= SeasonTint;
		}
	}
	return Color;
}

void ASKProceduralWorldBuilder::AddBox(UHierarchicalInstancedStaticMeshComponent* Group,
	const FVector& Center, const FVector& SizeCm, float YawDeg)
{
	// BasicShape Cube berukuran 100 cm.
	const FTransform T(FRotator(0.f, YawDeg, 0.f), Center, SizeCm / 100.f);
	Group->AddInstance(T);
}

void ASKProceduralWorldBuilder::BeginPlay()
{
	Super::BeginPlay();
	LoadVisualSettings();
	Rng.Initialize(WorldSeed);
	WaterGroup    = MakeGroup(TEXT("Water"),    TEXT("/Engine/BasicShapes/Cube.Cube"),
		MaterialColor(TEXT("water"), FLinearColor(0.19f, 0.105f, 0.035f), TEXT("riparian")), false, 0.f, false);
	BankGroup     = MakeGroup(TEXT("Banks"),    TEXT("/Engine/BasicShapes/Cube.Cube"),
		MaterialColor(TEXT("mud"), FLinearColor(0.27f, 0.19f, 0.105f)), false, 0.f, true);
	WoodGroup     = MakeGroup(TEXT("Wood"),     TEXT("/Engine/BasicShapes/Cube.Cube"),
		MaterialColor(TEXT("wood"), FLinearColor(0.31f, 0.19f, 0.095f)), true, 0.f, true);
	RoofGroup     = MakeGroup(TEXT("Roofs"),    TEXT("/Engine/BasicShapes/Cone.Cone"),
		MaterialColor(TEXT("boat"), FLinearColor(0.24f, 0.12f, 0.055f)), true, 0.f, false);
	TrunkGroup    = MakeGroup(TEXT("Trunks"),   TEXT("/Engine/BasicShapes/Cylinder.Cylinder"),
		MaterialColor(TEXT("wood"), FLinearColor(0.30f, 0.21f, 0.13f)), false, VegetationCullDistanceCm, true);
	CanopyGroup   = MakeGroup(TEXT("Canopy"),   TEXT("/Engine/BasicShapes/Sphere.Sphere"),
		MaterialColor(TEXT("foliage"), FLinearColor(0.105f, 0.19f, 0.075f), TEXT("peat_forest")), false, VegetationCullDistanceCm, false);
	MangroveGroup = MakeGroup(TEXT("Mangrove"), TEXT("/Engine/BasicShapes/Sphere.Sphere"),
		MaterialColor(TEXT("foliage"), FLinearColor(0.105f, 0.19f, 0.075f), TEXT("shallow_tide")), false, VegetationCullDistanceCm, false);
	RiparianGroup = MakeGroup(TEXT("Riparian"), TEXT("/Engine/BasicShapes/Sphere.Sphere"),
		MaterialColor(TEXT("foliage"), FLinearColor(0.105f, 0.19f, 0.075f), TEXT("riparian")), false, VegetationCullDistanceCm, false);
	RockGroup     = MakeGroup(TEXT("Rocks"),    TEXT("/Engine/BasicShapes/Sphere.Sphere"),
		MaterialColor(TEXT("mud"), FLinearColor(0.27f, 0.19f, 0.105f)), false, VegetationCullDistanceCm, true);

	BuildRiverAndBanks();
	BuildDockAndHouses();
	BuildVegetation();
	BuildBoatsAndProps();
	UE_LOG(LogTemp, Log, TEXT("SKProceduralWorldBuilder: dunia prosedural dibangun (seed %d)"),
		WorldSeed);
}

void ASKProceduralWorldBuilder::LoadVisualSettings()
{
	const UGameInstance* GameInstance = GetGameInstance();
	const USKRuntimeDataSubsystem* RuntimeData = GameInstance
		? GameInstance->GetSubsystem<USKRuntimeDataSubsystem>() : nullptr;
	FString Json;
	TSharedPtr<FJsonObject> Root;
	const TSharedPtr<FJsonObject>* Procedural = nullptr;
	if (!RuntimeData || !RuntimeData->GetDocument(TEXT("visuals"), Json) ||
		!FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Json), Root) || !Root.IsValid() ||
		!Root->TryGetObjectField(TEXT("procedural"), Procedural) || !Procedural || !Procedural->IsValid())
	{
		return;
	}
	double Seed = 0.0, Trees = 0.0, CullMeters = 0.0;
	if (Root->TryGetNumberField(TEXT("world_seed"), Seed) && FMath::IsFinite(Seed) &&
		Seed >= 0.0 && Seed <= MAX_int32)
	{
		WorldSeed = FMath::RoundToInt(Seed);
	}
	if (Procedural->Get()->TryGetNumberField(TEXT("max_tree_instances"), Trees) &&
		FMath::IsFinite(Trees) && Trees >= 1.0 && Trees <= 2000.0)
	{
		TreeCount = FMath::RoundToInt(Trees);
	}
	if (Procedural->Get()->TryGetNumberField(TEXT("vegetation_cull_m"), CullMeters) &&
		FMath::IsFinite(CullMeters) && CullMeters >= 50.0 && CullMeters <= 1000.0)
	{
		VegetationCullDistanceCm = (float)CullMeters * 100.f;
	}
	if (APlayerController* PC = GetWorld() ? GetWorld()->GetFirstPlayerController() : nullptr)
	{
		if (ASKPlayerCharacter* Player = Cast<ASKPlayerCharacter>(PC->GetPawn()))
		{
			if (Player->SeasonWeather && Player->SeasonWeather->Season == TEXT("Kemarau"))
			{
				VisualSeason = TEXT("dry");
			}
		}
	}
}

void ASKProceduralWorldBuilder::BuildRiverAndBanks()
{
	const TArray<FVector> Line = RiverCenterline();
	for (int32 i = 0; i + 1 < Line.Num(); ++i)
	{
		const FVector A = Line[i], B = Line[i + 1];
		const FVector Mid = (A + B) * 0.5f;
		const float Len = FVector::Dist(A, B) + 200.f;
		const float Yaw = FMath::RadiansToDegrees(FMath::Atan2(B.Y - A.Y, B.X - A.X));
		// Air: permukaan Z=0, tebal 40 cm ke bawah.
		AddBox(WaterGroup, Mid + FVector(0, 0, -20.f),
			FVector(Len, RiverHalfWidthCm * 2.f, 40.f), Yaw);
		// Tepian lumpur/hutan di kedua sisi, lebih tinggi dari air.
		const FVector Side = FVector(-FMath::Sin(FMath::DegreesToRadians(Yaw)),
			FMath::Cos(FMath::DegreesToRadians(Yaw)), 0.f);
		for (float S : {-1.f, 1.f})
		{
			AddBox(BankGroup,
				Mid + Side * S * (RiverHalfWidthCm + 2500.f) + FVector(0, 0, 60.f),
				FVector(Len, 5000.f, 160.f), Yaw);
		}
	}
}

void ASKProceduralWorldBuilder::BuildDockAndHouses()
{
	// Dermaga di dekat titik spawn (world_layout dock x 3.5..17 m, z -2.2 m).
	for (int32 i = 0; i < 14; ++i)
	{
		AddBox(WoodGroup, FVector(-220.f, 350.f + i * 100.f, 90.f),
			FVector(300.f, 96.f, 18.f));
	}
	for (int32 i = 0; i < 6; ++i)
	{
		AddBox(WoodGroup, FVector(-340.f + (i % 2) * 240.f, 400.f + (i / 2) * 600.f, 0.f),
			FVector(24.f, 24.f, 220.f));
	}
	// Rumah lanting: panggung kayu + dinding + atap kerucut (placeholder).
	const TArray<FVector> Line = RiverCenterline();
	for (int32 h = 0; h < 8; ++h)
	{
		const FVector Base = Line[3 + h] + FVector(0.f, (h % 2 ? -1.f : 1.f) * 1500.f, 0.f);
		AddBox(WoodGroup, Base + FVector(0, 0, 130.f), FVector(700.f, 600.f, 30.f));
		AddBox(WoodGroup, Base + FVector(0, 0, 330.f), FVector(620.f, 520.f, 370.f));
		const FTransform Roof(FRotator::ZeroRotator, Base + FVector(0, 0, 700.f),
			FVector(8.f, 7.f, 4.f));
		RoofGroup->AddInstance(Roof);
		for (float Dx : {-300.f, 300.f})
			for (float Dy : {-250.f, 250.f})
				AddBox(WoodGroup, Base + FVector(Dx, Dy, 40.f), FVector(26.f, 26.f, 260.f));
	}
}

void ASKProceduralWorldBuilder::BuildVegetation()
{
	const TArray<FVector> Line = RiverCenterline();
	int32 Placed = 0, Guard = 0;
	while (Placed < TreeCount && Guard++ < TreeCount * 20)
	{
		const FVector Anchor = Line[Rng.RandRange(0, Line.Num() - 1)];
		const FVector P = Anchor + FVector(Rng.FRandRange(-4500.f, 4500.f),
			Rng.FRandRange(-4500.f, 4500.f), 0.f);
		const bool bMangrove = IsPointInRiver(P, 500.f) && !IsPointInRiver(P, -350.f);
		const bool bRiparian = !bMangrove && IsPointInRiver(P, 1800.f);
		if (IsPointInRiver(P, -200.f)) { continue; } // jangan di tengah air
		const float H = Rng.FRandRange(500.f, 1100.f);
		const FTransform Trunk(FRotator(0.f, Rng.FRandRange(0.f, 360.f), 0.f),
			P + FVector(0, 0, H * 0.5f), FVector(0.5f, 0.5f, H / 100.f));
		TrunkGroup->AddInstance(Trunk);
		const float Crown = Rng.FRandRange(3.5f, 6.5f);
		const FTransform Top(FRotator::ZeroRotator, P + FVector(0, 0, H + Crown * 40.f),
			FVector(Crown, Crown, Crown * 0.8f));
		(bMangrove ? MangroveGroup : (bRiparian ? RiparianGroup : CanopyGroup))->AddInstance(Top);
		++Placed;
	}
}

void ASKProceduralWorldBuilder::BuildBoatsAndProps()
{
	// Klotok placeholder: lambung + kabin + tiang, tertambat di dermaga.
	const FVector Boat(-220.f, 1900.f, 30.f);
	AddBox(WoodGroup, Boat, FVector(220.f, 900.f, 90.f));
	AddBox(WoodGroup, Boat + FVector(0, -120.f, 130.f), FVector(180.f, 340.f, 170.f));
	AddBox(RoofGroup, Boat + FVector(0, 320.f, 220.f), FVector(20.f, 20.f, 420.f));
	// Penanda spot bubu/jala: pelampung kayu kecil di tepi sungai.
	const TArray<FVector> Line = RiverCenterline();
	for (int32 i = 1; i < Line.Num() - 1; i += 2)
	{
		AddBox(WoodGroup, Line[i] + FVector(0.f, (i % 4 == 1 ? -1.f : 1.f) * 800.f, 25.f),
			FVector(60.f, 60.f, 50.f));
	}
	for (int32 i = 0; i < 4; ++i)
	{
		const FVector DockProp(-230.f, 600.f + i * 270.f, 140.f);
		AddBox(WoodGroup, DockProp, FVector(75.f, 75.f, 75.f));
		AddBox(WoodGroup, DockProp + FVector(0.f, 0.f, 95.f), FVector(18.f, 18.f, 110.f));
		AddBox(RoofGroup, DockProp + FVector(0.f, 0.f, 155.f), FVector(50.f, 50.f, 24.f));
	}
	for (int32 i = 0; i < 48; ++i)
	{
		const FVector Anchor = Line[Rng.RandRange(0, Line.Num() - 1)];
		const FVector Rock = Anchor + FVector(Rng.FRandRange(-2600.f, 2600.f),
			Rng.FRandRange(-2600.f, 2600.f), 65.f);
		if (!IsPointInRiver(Rock, -1200.f))
		{
			const float Scale = Rng.FRandRange(0.35f, 0.85f);
			RockGroup->AddInstance(FTransform(FRotator(0.f, Rng.FRandRange(0.f, 360.f), 0.f),
				Rock, FVector(Scale, Scale * 0.8f, Scale * 0.55f)));
		}
	}
}
