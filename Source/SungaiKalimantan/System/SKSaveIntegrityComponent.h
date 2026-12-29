#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"

#include "SKSaveIntegrityComponent.generated.h"
/** Anti-cheat save: checksum, versi, deteksi edit uang/inventaris. */
UCLASS(ClassGroup=(SungaiKalimantan),meta=(BlueprintSpawnableComponent))
class USKSaveIntegrityComponent : public UActorComponent
{ GENERATED_BODY()
public:
 USKSaveIntegrityComponent();

 UFUNCTION(BlueprintCallable) int64 Checksum(int64 Rupiah,int32 Items,int32 Version) const;
 UFUNCTION(BlueprintCallable) bool Verify(int64 Rupiah,int32 Items,int32 Version,int64 Expected) const;

};
