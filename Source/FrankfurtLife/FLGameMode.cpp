#include "FLGameMode.h"
#include "FLPlayerCharacter.h"

AFLGameMode::AFLGameMode()
{
    DefaultPawnClass = AFLPlayerCharacter::StaticClass();
}
