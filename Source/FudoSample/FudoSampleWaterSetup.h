// Copyright (c) 2026 munimaru62o
// See the LICENSE file for the license terms.

#pragma once

#include "Areas/FudoWaterArea.h"
#include "CoreMinimal.h"

#include "FudoSampleWaterSetup.generated.h"

class UFudoTerrain;
class UFudoWater;

/**
 * @class AFudoSampleWaterSetup
 * @brief Sets up a whole level to watch the water: builds the terrain, fills a pool, and opens its dam after a few seconds.
 *
 * Place one in a level that has no other AFudoWaterArea, and press Play.
 * It is a water area itself, so its box is both the area of the water and the space that the terrain is built in:
 * - A pool on high ground, on the side of the box toward -X
 * - A dam across the middle
 * - Low ground on the other side, with rocks that the water flows around and a pit that it fills first
 * - A wall around all of it
 *
 * The layout follows the size of the box, which has to be at least 16 x 16 x 8 terrain cells.
 */
UCLASS()
class FUDOSAMPLE_API AFudoSampleWaterSetup : public AFudoWaterArea
{
    GENERATED_BODY()

  protected:
    virtual void BeginPlay() override;

  private:
    void BuildTerrain(UFudoTerrain& terrain) const;
    void FillPool(const UFudoTerrain& terrain, UFudoWater& water) const;

    /** Digs a gap in the middle of the dam. */
    void OpenDam();

    /** Queues an edit of the cells from min to max (both included), counted from the first cell of the box. */
    void FillCells(UFudoTerrain& terrain, const FIntVector& min, const FIntVector& max, int32 materialId) const;

    /** The terrain of this actor's world, or null if there is no Fudo world. */
    UFudoTerrain* FindTerrain() const;

    /** The X of the cells of the dam, counted from the first cell of the box. */
    int32 GetDamX() const { return Size.X / 2 - 1; }

  private:
    /** The material of the terrain: an ID in the materials table (1 is stone in the sample's table). */
    UPROPERTY(EditAnywhere, Category = "Fudo", meta = (ClampMin = "1", ClampMax = "65535"))
    int32 GroundMaterialId = 1;

    /** The depth of the water in the pool when play begins. Water above the dam flows over it. */
    UPROPERTY(EditAnywhere, Category = "Fudo", meta = (ClampMin = "0", Units = "Centimeters"))
    double PoolDepth = 100.0;

    /** When the dam opens, in seconds after play begins. 0 to keep it closed, e.g. to dig through it by hand. */
    UPROPERTY(EditAnywhere, Category = "Fudo", meta = (ClampMin = "0", Units = "Seconds"))
    float DamOpenSeconds = 5.0f;

    /** Whether to show the terrain and the water (UFudoDebugSubsystem). It does nothing in a shipping build. */
    UPROPERTY(EditAnywhere, Category = "Fudo")
    bool bShowDebugViews = true;

    /** The first terrain cell in the box. Set when play begins. */
    FIntVector FirstCell = FIntVector::ZeroValue;

    /** The number of terrain cells in the box along each axis. Set when play begins. */
    FIntVector Size = FIntVector::ZeroValue;
};
