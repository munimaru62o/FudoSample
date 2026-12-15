// Copyright (c) 2026 munimaru62o
// See the LICENSE file for the license terms.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"

#include "FudoSamplePlayerController.generated.h"

class UFudoWorldSubsystem;

/**
 * @class AFudoSamplePlayerController
 * @brief Edits the Fudo terrain where the camera looks: the left mouse button digs, the right one places a material.
 *
 * The cell is picked with UFudoWorldSubsystem::TraceTerrain, along the view up to TraceDistance.
 * Digging empties the first filled cell, and placing fills the cell in front of it.
 * Outside shipping builds, the picked cell is outlined every frame.
 */
UCLASS()
class FUDOSAMPLE_API AFudoSamplePlayerController : public APlayerController
{
    GENERATED_BODY()

  public:
    AFudoSamplePlayerController();

  public:
    virtual void Tick(float DeltaSeconds) override;

  protected:
    virtual void SetupInputComponent() override;

  private:
    void Dig();
    void Place();

    /** The subsystem of this controller's world, or null if there is no Fudo world. */
    UFudoWorldSubsystem* FindFudoWorld() const;

    /** Picks the cell the camera looks at. Returns false if no filled cell is within TraceDistance. */
    bool TraceView(const UFudoWorldSubsystem& subsystem, FIntVector& outHitCell, FIntVector& outCellBefore) const;

  private:
    /** How far from the camera cells can be picked, in centimeters. */
    UPROPERTY(EditAnywhere, Category = "Fudo", meta = (ClampMin = "0"))
    double TraceDistance = 5000.0;

    /** The material that the right mouse button places: an ID in the materials table (1 is stone in the sample's table). */
    UPROPERTY(EditAnywhere, Category = "Fudo", meta = (ClampMin = "0", ClampMax = "65535"))
    int32 PlaceMaterialId = 1;
};
