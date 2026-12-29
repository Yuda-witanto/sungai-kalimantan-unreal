#pragma once
#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "SKTypes.h"
#include "SKSaveGame.generated.h"
/** Save tahap 7: uang, inventaris, posisi, alat, waktu, bubu terpasang. */
UCLASS(Blueprintable) class SUNGAIKALIMANTAN_API USKSaveGame:public USaveGame{GENERATED_BODY() public:
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan") int32 MoneyRupiah=0;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan") TArray<FSKCatchResult> Catches;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan") FVector PlayerLocationCm=FVector::ZeroVector;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan") ESKTool CurrentTool=ESKTool::Pancing;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan") float DayMinutes=440.f;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan") TArray<FVector> BubuLocationsCm;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan") int32 SaveVersion=7;
};
