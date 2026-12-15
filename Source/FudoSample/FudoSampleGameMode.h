// Copyright (c) 2026 munimaru62o
// See the LICENSE file for the license terms.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"

#include "FudoSampleGameMode.generated.h"

/**
 * @class AFudoSampleGameMode
 * @brief The sample's game mode: a flying camera (the default pawn) with AFudoSamplePlayerController to edit the terrain.
 *
 * It is the project's default game mode (DefaultEngine.ini). A level that sets another game mode in its World Settings
 * does not use it.
 */
UCLASS()
class FUDOSAMPLE_API AFudoSampleGameMode : public AGameModeBase
{
    GENERATED_BODY()

  public:
    AFudoSampleGameMode();
};
