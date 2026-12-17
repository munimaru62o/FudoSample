// Copyright (c) 2026 munimaru62o
// See the LICENSE file for the license terms.

#include "Game/FudoSampleGameMode.h"

#include "Game/FudoSamplePlayerController.h"

AFudoSampleGameMode::AFudoSampleGameMode()
{
    PlayerControllerClass = AFudoSamplePlayerController::StaticClass();
}
