#pragma once
#include "CoreMinimal.h"
#include "SKTypes.h"
#include "SKTypesExtra.generated.h"
UENUM(BlueprintType) enum class ESKHabitat:uint8{SungaiBesar,AnakSungai,Rawa,Bakau,Danau,Hutan};
UENUM(BlueprintType) enum class ESKWeather:uint8{Cerah,Mendung,Hujan,HujanLebat,Kabut};
UENUM(BlueprintType) enum class ESKQuestState:uint8{Tersedia,Aktif,Selesai,Gagal};
USTRUCT(BlueprintType) struct FSKFloraRow:public FTableRowBase{GENERATED_BODY()
 UPROPERTY(EditAnywhere,BlueprintReadWrite)FText DisplayName;
 UPROPERTY(EditAnywhere,BlueprintReadWrite)ESKHabitat Habitat=ESKHabitat::Hutan;
 UPROPERTY(EditAnywhere,BlueprintReadWrite)float Density=1.f;
 UPROPERTY(EditAnywhere,BlueprintReadWrite)bool bHarvestable=false;};
USTRUCT(BlueprintType) struct FSKQuest{GENERATED_BODY()
 UPROPERTY(EditAnywhere,BlueprintReadWrite)FName Id;
 UPROPERTY(EditAnywhere,BlueprintReadWrite)FText Title;
 UPROPERTY(EditAnywhere,BlueprintReadWrite)FName TargetSpecies;
 UPROPERTY(EditAnywhere,BlueprintReadWrite)int32 RequiredCount=1;
 UPROPERTY(BlueprintReadOnly)int32 Progress=0;
 UPROPERTY(EditAnywhere,BlueprintReadWrite)int32 RewardRupiah=50000;
 UPROPERTY(BlueprintReadOnly)ESKQuestState State=ESKQuestState::Tersedia;};
