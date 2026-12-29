#include "SKProceduralWorldBuilder.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"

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

UInstancedStaticMeshComponent* ASKProceduralWorldBuilder::MakeGroup(const FName& Name,
	const TCHAR* MeshPath, const FLinearColor& Color, bool bCastShadow, float CullDistanceCm)
{
	UInstancedStaticMeshComponent* Group =
		CreateDefaultSubobject<UInstancedStaticMeshComponent>(Name);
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
	Group->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	return Group;
}

void ASKProceduralWorldBuilder::AddBox(UInstancedStaticMeshComponent* Group,
	const FVector& Center, const FVector& SizeCm, float YawDeg)
{
	// BasicShape Cube berukuran 100 cm.
	const FTransform T(FRotator(0.f, YawDeg, 0.f), Center, SizeCm / 100.f);
	Group->AddInstance(T);
}

void ASKProceduralWorldBuilder::BeginPlay()
{
	Super::BeginPlay();
	Rng.Initialize(WorldSeed);
	WaterGroup    = MakeGroup(TEXT("Water"),    TEXT("/Engine/BasicShapes/Cube.Cube"),
		FLinearColor(0.05f, 0.23f, 0.28f), false, 0.f);
	BankGroup     = MakeGroup(TEXT("Banks"),    TEXT("/Engine/BasicShapes/Cube.Cube"),
		FLinearColor(0.32f, 0.26f, 0.16f), false, 0.f);
	WoodGroup     = MakeGroup(TEXT("Wood"),     TEXT("/Engine/BasicShapes/Cube.Cube"),
		FLinearColor(0.42f, 0.29f, 0.17f), true, 0.f);
	RoofGroup     = MakeGroup(TEXT("Roofs"),    TEXT("/Engine/BasicShapes/Cone.Cone"),
		FLinearColor(0.55f, 0.30f, 0.14f), true, 0.f);
	TrunkGroup    = MakeGroup(TEXT("Trunks"),   TEXT("/Engine/BasicShapes/Cylinder.Cylinder"),
		FLinearColor(0.30f, 0.21f, 0.13f), false, VegetationCullDistanceCm);
	CanopyGroup   = MakeGroup(TEXT("Canopy"),   TEXT("/Engine/BasicShapes/Sphere.Sphere"),
		FLinearColor(0.10f, 0.35f, 0.14f), false, VegetationCullDistanceCm);
	MangroveGroup = MakeGroup(TEXT("Mangrove"), TEXT("/Engine/BasicShapes/Sphere.Sphere"),
		FLinearColor(0.16f, 0.42f, 0.20f), false, VegetationCullDistanceCm);

	BuildRiverAndBanks();
	BuildDockAndHouses();
	BuildVegetation();
	BuildBoatsAndProps();
	UE_LOG(LogTemp, Log, TEXT("SKProceduralWorldBuilder: dunia prosedural dibangun (seed %d)"),
		WorldSeed);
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
		if (IsPointInRiver(P, -200.f)) { continue; } // jangan di tengah air
		const float H = Rng.FRandRange(500.f, 1100.f);
		const FTransform Trunk(FRotator(0.f, Rng.FRandRange(0.f, 360.f), 0.f),
			P + FVector(0, 0, H * 0.5f), FVector(0.5f, 0.5f, H / 100.f));
		TrunkGroup->AddInstance(Trunk);
		const float Crown = Rng.FRandRange(3.5f, 6.5f);
		const FTransform Top(FRotator::ZeroRotator, P + FVector(0, 0, H + Crown * 40.f),
			FVector(Crown, Crown, Crown * 0.8f));
		(bMangrove ? MangroveGroup : CanopyGroup)->AddInstance(Top);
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
}
