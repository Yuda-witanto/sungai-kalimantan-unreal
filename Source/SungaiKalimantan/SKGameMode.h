#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "SKGameMode.generated.h"

UCLASS()
class ASKGameMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    ASKGameMode();
protected:
    virtual void BeginPlay() override;
};
