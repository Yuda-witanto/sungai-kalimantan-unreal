#include "Hydro/SKKlotokBuoyancyComponent.h"
#include "Hydro/SKRiverFlowFieldSubsystem.h"
#include "Components/PrimitiveComponent.h"
#include "Engine/World.h"

USKKlotokBuoyancyComponent::USKKlotokBuoyancyComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	// 8 probe: X haluan(+)/buritan(-), Y kanan(+)/kiri(-), Z lunas.
	for (float X : {260.f, 90.f, -90.f, -260.f})
		for (float Y : {-55.f, 55.f})
			ProbeOffsetsCm.Add(FVector(X, Y, -25.f));
}

float USKKlotokBuoyancyComponent::ProbeBuoyancyN(float SubmergedDepthCm,
	float FullDepthCm, float VolumeM3, float DensityKgPerM3)
{
	const float Frac = FMath::Clamp(SubmergedDepthCm / FMath::Max(FullDepthCm, 1.f), 0.f, 1.f);
	return DensityKgPerM3 * VolumeM3 * Frac * 9.81f; // rho * V * g
}

float USKKlotokBuoyancyComponent::QuadraticDragN(float RelativeSpeedMPerSec, float Coefficient)
{
	return -Coefficient * RelativeSpeedMPerSec * FMath::Abs(RelativeSpeedMPerSec);
}

void USKKlotokBuoyancyComponent::TickComponent(float DeltaTime, ELevelTick TickType,
	FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	AActor* Owner = GetOwner();
	UPrimitiveComponent* Body = Owner ? Cast<UPrimitiveComponent>(Owner->GetRootComponent()) : nullptr;
	if (!Body || !Body->IsSimulatingPhysics()) { return; }

	USKRiverFlowFieldSubsystem* River = GetWorld()
		? GetWorld()->GetSubsystem<USKRiverFlowFieldSubsystem>() : nullptr;
	const float SurfaceZ = River ? River->WaterSurfaceZCm : 0.f;
	const FTransform Xform = Owner->GetActorTransform();

	// Sub-step tetap agar gaya apung stabil di frame rate rendah (Android).
	const int32 Steps = FMath::Clamp(FMath::CeilToInt(DeltaTime / (1.f / 120.f)), 1, 4);
	for (int32 Step = 0; Step < Steps; ++Step)
	{
		for (const FVector& Local : ProbeOffsetsCm)
		{
			const FVector World = Xform.TransformPosition(Local);
			const float SubmergedCm = SurfaceZ - World.Z;
			if (SubmergedCm <= 0.f) { continue; }
			const float ForceN = ProbeBuoyancyN(SubmergedCm, ProbeSubmergeDepthCm,
				ProbeVolumeM3, WaterDensityKgPerM3);
			// N = kg*m/s^2 -> gaya Unreal kg*cm/s^2: kali 100.
			Body->AddForceAtLocation(FVector(0.f, 0.f, ForceN * 100.f), World);
		}

		// Drag + dorongan arus terhadap kecepatan relatif air.
		const FSKRiverSample Sample = River
			? River->SampleRiver(Owner->GetActorLocation()) : FSKRiverSample();
		const FVector RelVelCm = Body->GetPhysicsLinearVelocity() - Sample.FlowVelocityCmPerSec;
		const FVector RelVelM = RelVelCm / 100.f;
		const FVector DragN(
			QuadraticDragN(RelVelM.X, QuadraticDrag),
			QuadraticDragN(RelVelM.Y, QuadraticDrag),
			QuadraticDragN(RelVelM.Z, QuadraticDrag * 2.f));
		Body->AddForce(DragN * 100.f);

		// Propulsi mesin sepanjang haluan + torsi kemudi (yaw).
		const FVector Forward = Owner->GetActorForwardVector();
		Body->AddForce(Forward * (Throttle * MaxThrustN * 100.f));
		Body->AddTorqueInRadians(FVector(0.f, 0.f,
			Rudder * MaxRudderTorqueNm * 100.f * FMath::Clamp(Body->GetPhysicsLinearVelocity().Size() / 300.f, 0.15f, 1.f)));
	}
	EngineRpm = FMath::Abs(Throttle) > 0.02f ? 900.f + FMath::Abs(Throttle) * 2200.f : 0.f;
}
