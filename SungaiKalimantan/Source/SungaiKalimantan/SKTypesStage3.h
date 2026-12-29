#pragma once
#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "SKTypes.h"
#include "SKTypesExtra.h"
#include "SKTypesStage3.generated.h"
/** Tahap 3: karakter, NPC, pasar, crafting, progresi, minimap, audio events. */
UENUM(BlueprintType) enum class ESKNPCRole:uint8{Pengepul,PembuatAlat,NelayanTua,IbuWarung,KepalaDesa,AnakSungai};
UENUM(BlueprintType) enum class ESKMaterial:uint8{Rotan,Bambu,KayuUlin,SeratNilon,Kawat,KainJala,UmpanCacing,UmpanUdangKecil,DaunNipah,Resin};
UENUM(BlueprintType) enum class ESKAudioEvent:uint8{AmbienceHutanSiang,AmbienceHutanMalam,SungaiArus,HujanDaun,BurungEnggang,BurungRangkong,KatakRawa,JangkrikMalam,PerahuKlotok,JalaTebar,JalaTarik,BubuPasang,BubuAngkat,PancingLempar,IkanSambar,KepitingCapit,UdangLompat,PasarPagi,DialogDesa,PetirJauh};
USTRUCT(BlueprintType) struct FSKCharacterStats{GENERATED_BODY()
 UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame)float Stamina=100.f;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame)float Hunger=100.f;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame)float SwimSpeed=220.f;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame)float CarryCapacityKg=25.f;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame)int32 Level=1;
 UPROPERTY(EditAnywhere,BlueprintReadWrite,SaveGame)int32 Experience=0;};
USTRUCT(BlueprintType) struct FSKProgressionRow:public FTableRowBase{GENERATED_BODY()
 UPROPERTY(EditAnywhere,BlueprintReadWrite)FText Title;
 UPROPERTY(EditAnywhere,BlueprintReadWrite)int32 RequiredXP=0;
 UPROPERTY(EditAnywhere,BlueprintReadWrite)float RodBonus=0.f;
 UPROPERTY(EditAnywhere,BlueprintReadWrite)float NetBonus=0.f;
 UPROPERTY(EditAnywhere,BlueprintReadWrite)float TrapBonus=0.f;
 UPROPERTY(EditAnywhere,BlueprintReadWrite)FText Unlock;};
USTRUCT(BlueprintType) struct FSKRecipeRow:public FTableRowBase{GENERATED_BODY()
 UPROPERTY(EditAnywhere,BlueprintReadWrite)FText DisplayName;
 UPROPERTY(EditAnywhere,BlueprintReadWrite)TMap<ESKMaterial,int32> Ingredients;
 UPROPERTY(EditAnywhere,BlueprintReadWrite)int32 CraftSeconds=30;
 UPROPERTY(EditAnywhere,BlueprintReadWrite)int32 RequiredLevel=1;
 UPROPERTY(EditAnywhere,BlueprintReadWrite)FText Result;};
USTRUCT(BlueprintType) struct FSKNPCRow:public FTableRowBase{GENERATED_BODY()
 UPROPERTY(EditAnywhere,BlueprintReadWrite)FText DisplayName;
 UPROPERTY(EditAnywhere,BlueprintReadWrite)ESKNPCRole Role=ESKNPCRole::NelayanTua;
 UPROPERTY(EditAnywhere,BlueprintReadWrite)FText Village;
 UPROPERTY(EditAnywhere,BlueprintReadWrite)TArray<FText> Greetings;
 UPROPERTY(EditAnywhere,BlueprintReadWrite)float PriceBias=1.f;};
USTRUCT(BlueprintType) struct FSKMinimapMarker{GENERATED_BODY()
 UPROPERTY(EditAnywhere,BlueprintReadWrite)FName Id;
 UPROPERTY(EditAnywhere,BlueprintReadWrite)FText Label;
 UPROPERTY(EditAnywhere,BlueprintReadWrite)FVector2D WorldXY=FVector2D::ZeroVector;
 UPROPERTY(EditAnywhere,BlueprintReadWrite)FLinearColor Color=FLinearColor::White;};
USTRUCT(BlueprintType) struct FSKAudioEventRow:public FTableRowBase{GENERATED_BODY()
 UPROPERTY(EditAnywhere,BlueprintReadWrite)ESKAudioEvent Event=ESKAudioEvent::AmbienceHutanSiang;
 UPROPERTY(EditAnywhere,BlueprintReadWrite)FString SoundPath;
 UPROPERTY(EditAnywhere,BlueprintReadWrite)float Volume=1.f;
 UPROPERTY(EditAnywhere,BlueprintReadWrite)float MinIntervalSec=5.f;
 UPROPERTY(EditAnywhere,BlueprintReadWrite)float MaxIntervalSec=30.f;
 UPROPERTY(EditAnywhere,BlueprintReadWrite)bool bLoop=false;};
