// Copyright (c) 2026 munimaru62o
// See the LICENSE file for the license terms.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "FudoSampleWaterSurface.generated.h"

class UBoxComponent;
class UMaterialInterface;
class UProceduralMeshComponent;

/**
 * @class AFudoSampleWaterSurface
 * @brief Draws the water of the level as a surface, with a material that reads the surface texture of UFudoWater.
 *
 * Place one in a level with an AFudoWaterArea. Where it is placed does not matter:
 * when play begins, it moves to the area of the water and makes a flat mesh over it, with one vertex for each column.
 * The material lifts each vertex to the water level, hides where it is dry, and shows how fast the water flows.
 *
 * This is how a game draws the water itself: Fudo only gives the texture (UFudoWater::GetSurfaceTexture).
 */
UCLASS()
class FUDOSAMPLE_API AFudoSampleWaterSurface : public AActor
{
    GENERATED_BODY()

  public:
    AFudoSampleWaterSurface();

  protected:
    virtual void BeginPlay() override;

  private:
    /**
     * Where the surface can be, which is also the bounds of the mesh (Surface uses it).
     * The mesh is flat and the material moves its vertices up and down, so the mesh's own bounds would not cover the water,
     * and the water would disappear when only its flat place is out of view.
     */
    UPROPERTY(VisibleAnywhere, Category = "Fudo")
    TObjectPtr<UBoxComponent> DrawBounds;

    UPROPERTY(VisibleAnywhere, Category = "Fudo")
    TObjectPtr<UProceduralMeshComponent> Surface;

    /**
     * The material of the surface. It gets the surface texture as its texture parameter SurfaceTexture,
     * and the width of a column (cm) as its scalar parameter ColumnSize.
     */
    UPROPERTY(EditAnywhere, Category = "Fudo")
    TObjectPtr<UMaterialInterface> Material;
};
