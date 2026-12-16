// Copyright (c) 2026 munimaru62o
// See the LICENSE file for the license terms.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Info.h"

#include "FudoSampleDebugViewSetup.generated.h"

/**
 * @class AFudoSampleDebugViewSetup
 * @brief Turns the debug views of Fudo on or off when play begins, and nothing else.
 *
 * Place one in a level that has no other setup actor, e.g. one whose terrain is captured by an AFudoCaptureArea.
 * Where it is placed does not matter. It does nothing in a shipping build.
 */
UCLASS()
class FUDOSAMPLE_API AFudoSampleDebugViewSetup : public AInfo
{
    GENERATED_BODY()

  protected:
    virtual void BeginPlay() override;

  private:
    /** Whether to show the terrain as cubes (UFudoDebugSubsystem::SetShowTerrain). */
    UPROPERTY(EditAnywhere, Category = "Fudo")
    bool bShowTerrain = true;

    /** Whether to show the water as blue boxes (UFudoDebugSubsystem::SetShowWater). */
    UPROPERTY(EditAnywhere, Category = "Fudo")
    bool bShowWater = true;
};
