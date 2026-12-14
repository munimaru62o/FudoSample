// Copyright (c) 2026 munimaru62o
// See the LICENSE file for the license terms.

#include "FudoSampleSetup.h"

#include "Components/BoxComponent.h"
#include "Engine/World.h"
#include "FudoWorldSubsystem.h"

// The Fudo plugin's debug module is left out of shipping builds
#if !UE_BUILD_SHIPPING
    #include "FudoDebugTerrainSubsystem.h"
#endif

DEFINE_LOG_CATEGORY_STATIC(LogFudoSample, Log, All);

namespace
{
/** The half size of a new box, in centimeters: 16 m x 16 m x 2 m, or 32 x 32 x 4 cells of 0.5 m. */
const FVector DefaultFillExtent(800.0, 800.0, 100.0);

/**
 * The first and last cell along one axis whose centers are inside [min, max], in centimeters.
 * The center of cell i is at (i + 0.5) * cellSize. Returns false if no center is inside.
 */
bool GetCellRange(double min, double max, double cellSize, int32& firstCell, int32& lastCell)
{
    firstCell = FMath::CeilToInt(min / cellSize - 0.5);
    lastCell = FMath::FloorToInt(max / cellSize - 0.5);
    return firstCell <= lastCell;
}
} // namespace

AFudoSampleSetup::AFudoSampleSetup()
{
    PrimaryActorTick.bCanEverTick = false;

    FillBox = CreateDefaultSubobject<UBoxComponent>(TEXT("FillBox"));
    FillBox->SetBoxExtent(DefaultFillExtent);
    FillBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    RootComponent = FillBox;
}

void AFudoSampleSetup::BeginPlay()
{
    Super::BeginPlay();

#if !UE_BUILD_SHIPPING
    if (bShowTerrain)
    {
        UFudoDebugTerrainSubsystem::SetShowTerrain(true);
    }
#endif

    // The Fudo world is created before the actors begin play
    UFudoWorldSubsystem* subsystem = GetWorld()->GetSubsystem<UFudoWorldSubsystem>();
    if (subsystem == nullptr || !subsystem->HasFudoWorld())
    {
        UE_LOG(LogFudoSample, Warning, TEXT("%s: there is no Fudo world to fill"), *GetName());
        return;
    }
    if (!FillBox->GetComponentRotation().IsNearlyZero())
    {
        UE_LOG(LogFudoSample, Warning, TEXT("%s: the box is rotated, but it is filled as if it were not"), *GetName());
    }

    const FVector center = FillBox->GetComponentLocation();
    const FVector extent = FillBox->GetScaledBoxExtent();
    const double cellSize = subsystem->GetCellSize();
    FIntVector min;
    FIntVector max;
    const bool hasCells = 
           GetCellRange(center.X - extent.X, center.X + extent.X, cellSize, min.X, max.X)
        && GetCellRange(center.Y - extent.Y, center.Y + extent.Y, cellSize, min.Y, max.Y)
        && GetCellRange(center.Z - extent.Z, center.Z + extent.Z, cellSize, min.Z, max.Z);
    if (!hasCells)
    {
        UE_LOG(LogFudoSample, Warning, TEXT("%s: the box is thinner than a cell on an axis, so no cell is filled"), *GetName());
        return;
    }
    subsystem->EnqueueFillBox(min, max, FillMaterialId);
}
