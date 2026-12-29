#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SKTypesStage3.h"
#include "SKMinimapComponent.generated.h"
/** Minimap sungai: marker desa/dermaga/bubu/pasar, konversi dunia ke UV. */
UCLASS(ClassGroup=(SungaiKalimantan),meta=(BlueprintSpawnableComponent))
class SUNGAIKALIMANTAN_API USKMinimapComponent:public UActorComponent{GENERATED_BODY() public:

 USKMinimapComponent();
 virtual void BeginPlay() override;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) float WorldExtentCm=200000.f;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) TArray<FSKMinimapMarker> Markers;
 UFUNCTION(BlueprintCallable) void AddMarker(FSKMinimapMarker M);
 UFUNCTION(BlueprintPure) FVector2D WorldToMinimapUV(FVector World) const;
 UFUNCTION(BlueprintPure) FSKMinimapMarker NearestMarker(FVector World) const;
 UFUNCTION(BlueprintPure) FText RegionMarkerLabel(FVector World) const;
 bool LoadMarkersJson(const FString& Json);
};
