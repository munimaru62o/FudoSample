// Copyright (c) 2026 munimaru62o
// See the LICENSE file for the license terms.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "FudoSampleDam.generated.h"

class UStaticMeshComponent;

/**
 * @class AFudoSampleDam
 * @brief A gate of a dam that opens a few seconds after play begins, letting the Fudo water and floating things through.
 *
 * Place one in a gap of a wall, in a level with a capture area (AFudoCaptureArea) around it,
 * then move and scale it in the viewport to fill the gap. Line it up with the terrain cells (0.5 m in the sample),
 * so opening it empties only its own cells.
 * Its mesh is static, so it is captured into the terrain like the walls, and blocks the water.
 * When it opens, it empties the terrain cells whose centers are inside its bounds and removes itself,
 * since the terrain is a copy of the level and does not follow the mesh by itself.
 */
UCLASS()
class FUDOSAMPLE_API AFudoSampleDam : public AActor
{
    GENERATED_BODY()

  public:
    AFudoSampleDam();

  protected:
    virtual void BeginPlay() override;

  private:
    void Open();

  private:
    /** The gate, which blocks the water through the terrain and the floating things through its collision. */
    UPROPERTY(VisibleAnywhere, Category = "Fudo")
    TObjectPtr<UStaticMeshComponent> Gate;

    /** When the gate opens, in seconds after play begins. 0 to keep it closed. */
    UPROPERTY(EditAnywhere, Category = "Fudo", meta = (ClampMin = "0", Units = "Seconds"))
    float OpenSeconds = 5.0f;
};
