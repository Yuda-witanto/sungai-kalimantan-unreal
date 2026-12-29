#include "SKGameMode.h"
#include "SKPlayerCharacter.h"

ASKGameMode::ASKGameMode()
{
    DefaultPawnClass = ASKPlayerCharacter::StaticClass();
}
