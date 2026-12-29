#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SKSaveManagerComponent.generated.h"
class USKInventoryComponent; class USKFishingComponent; class USKBubuComponent;
/** Save/load slot lokal Android (UGameplayStatics SaveGameToSlot). */
UCLASS(ClassGroup=(SungaiKalimantan),meta=(BlueprintSpawnableComponent))
class SUNGAIKALIMANTAN_API USKSaveManagerComponent:public UActorComponent{GENERATED_BODY() public:
 UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="SungaiKalimantan") FString SlotName=TEXT("SungaiKalimantanSave");
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan") bool SaveNow(float DayMinutes);
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan") bool LoadNow(float& OutDayMinutes);
 static bool IsValidSaveVersion(int32 Version){return Version>=1&&Version<=11;}
};
