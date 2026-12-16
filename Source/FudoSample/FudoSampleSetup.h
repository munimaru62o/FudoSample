// Copyright (c) 2026 munimaru62o
// See the LICENSE file for the license terms.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "FudoSampleSetup.generated.h"

class UBoxComponent;

/**
 * @class AFudoSampleSetup
 * @brief Sets up a sample level: fills the terrain cells inside its box with a material when play begins.
 *
 * Place one in a level, then move and scale its box in the viewport to choose the cells.
 * The cells whose centers are inside the box are filled, so the box does not have to line up with the cells.
 * The box is treated as not rotated, since cells are aligned with the axes.
 */
UCLASS()
class FUDOSAMPLE_API AFudoSampleSetup : public AActor
{
    GENERATED_BODY()

  public:
    AFudoSampleSetup();

  protected:
    virtual void BeginPlay() override;

  private:
    /** The cells to fill. Not drawn in game and without collision. */
    UPROPERTY(VisibleAnywhere, Category = "Fudo")
    TObjectPtr<UBoxComponent> FillBox;

    /** The material to fill the box with: an ID in the materials table (1 is stone in the sample's table). */
    UPROPERTY(EditAnywhere, Category = "Fudo", meta = (ClampMin = "0", ClampMax = "65535"))
    int32 FillMaterialId = 1;

    /** Whether to show the terrain as cubes (UFudoDebugSubsystem::SetShowTerrain). It does nothing in a shipping build. */
    UPROPERTY(EditAnywhere, Category = "Fudo")
    bool bShowTerrain = true;

    /** Whether to show the water as blue boxes (UFudoDebugSubsystem::SetShowWater). It does nothing in a shipping build. */
    UPROPERTY(EditAnywhere, Category = "Fudo")
    bool bShowWater = true;
};
