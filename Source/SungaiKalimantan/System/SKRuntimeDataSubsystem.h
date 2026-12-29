#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "SKRuntimeDataSubsystem.generated.h"

UCLASS()
class SUNGAIKALIMANTAN_API USKRuntimeDataSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	bool GetDocument(FName Id, FString& OutJson) const;

private:
	TMap<FName, FString> Documents;
};
