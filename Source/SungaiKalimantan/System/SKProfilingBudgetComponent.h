#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SKProfilingBudgetComponent.generated.h"
USTRUCT(BlueprintType) struct FSKProfilingBudget{
 GENERATED_BODY()
 UPROPERTY(BlueprintReadWrite) float FrameMs=33.3f;
 UPROPERTY(BlueprintReadWrite) float GameThreadMs=12.f;
 UPROPERTY(BlueprintReadWrite) float RenderThreadMs=14.f;
 UPROPERTY(BlueprintReadWrite) float GpuMs=24.f;
 UPROPERTY(BlueprintReadWrite) int32 DrawCalls=650;
 UPROPERTY(BlueprintReadWrite) int32 TrianglesVisible=900000;
 UPROPERTY(BlueprintReadWrite) int32 TextureMemoryMB=650;
 UPROPERTY(BlueprintReadWrite) int32 ActiveFauna=60;
};
/** Budget profiling Android: pelanggaran menghasilkan saran penurunan
 *  kualitas spesifik, bukan sekadar angka FPS. */
UCLASS(ClassGroup=(SungaiKalimantan),meta=(BlueprintSpawnableComponent))
class SUNGAIKALIMANTAN_API USKProfilingBudgetComponent:public UActorComponent{
 GENERATED_BODY() public:
 UPROPERTY(EditAnywhere,BlueprintReadWrite) FSKProfilingBudget Budget;
 UFUNCTION(BlueprintPure) TArray<FString> Evaluate(float FrameMs,int32 DrawCalls,int32 Triangles,int32 TextureMB) const;
 UFUNCTION(BlueprintPure) float Headroom01(float FrameMs) const;
};
