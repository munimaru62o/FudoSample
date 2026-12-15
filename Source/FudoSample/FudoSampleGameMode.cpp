// Copyright (c) 2026 munimaru62o
// See the LICENSE file for the license terms.

#include "FudoSampleGameMode.h"

#include "FudoSamplePlayerController.h"

AFudoSampleGameMode::AFudoSampleGameMode()
{
    PlayerControllerClass = AFudoSamplePlayerController::StaticClass();
}
