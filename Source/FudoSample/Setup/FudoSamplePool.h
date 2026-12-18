// Copyright (c) 2026 munimaru62o
// See the LICENSE file for the license terms.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "FudoSamplePool.generated.h"

class UBoxComponent;

/**
 * @class AFudoSamplePool
 * @brief Fills a pool of the level with Fudo water when play begins.
 *
 * Place one in a level with a water area (AFudoWaterArea), then move and scale its box in the viewport over the pool:
 * its bottom on the floor of the pool, and its top where the water should be.
 * Every column of terrain cells whose center is inside the box gets water as deep as the box,
 * so the water is calm from the start on a flat floor. On an uneven floor it flows until it is level.
 * The box is treated as not rotated, since cells are aligned with the axes.
 */
UCLASS()
class FUDOSAMPLE_API AFudoSamplePool : public AActor
{
    GENERATED_BODY()

  public:
    AFudoSamplePool();

  protected:
    virtual void BeginPlay() override;

  private:
    /** The water to add. Not drawn in game and without collision. */
    UPROPERTY(VisibleAnywhere, Category = "Fudo")
    TObjectPtr<UBoxComponent> WaterBox;
};
