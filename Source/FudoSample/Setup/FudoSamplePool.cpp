// Copyright (c) 2026 munimaru62o
// See the LICENSE file for the license terms.

#include "Setup/FudoSamplePool.h"

#include "Components/BoxComponent.h"
#include "Engine/World.h"
#include "FudoSampleLog.h"
#include "Grid/FudoGridLibrary.h"
#include "World/FudoTerrain.h"
#include "World/FudoWater.h"
#include "World/FudoWorldSubsystem.h"

namespace
{
/** The half size of a new box, in centimeters: 8 m x 8 m, 1 m deep. */
const FVector DefaultWaterExtent(400.0, 400.0, 50.0);
} // namespace

AFudoSamplePool::AFudoSamplePool()
{
    PrimaryActorTick.bCanEverTick = false;

    WaterBox = CreateDefaultSubobject<UBoxComponent>(TEXT("WaterBox"));
    WaterBox->SetBoxExtent(DefaultWaterExtent);
    WaterBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    RootComponent = WaterBox;
}

void AFudoSamplePool::BeginPlay()
{
    Super::BeginPlay();

    // The Fudo world is created before the actors begin play
    const UFudoWorldSubsystem* subsystem = GetWorld()->GetSubsystem<UFudoWorldSubsystem>();
    const UFudoTerrain* terrain = subsystem != nullptr ? subsystem->GetTerrain() : nullptr;
    UFudoWater* water = subsystem != nullptr ? subsystem->GetWater() : nullptr;
    if (terrain == nullptr || water == nullptr)
    {
        UE_LOG(LogFudoSample, Warning, TEXT("%s: there is no Fudo water to fill the pool with"), *GetName());
        return;
    }
    if (!WaterBox->GetComponentRotation().IsNearlyZero())
    {
        UE_LOG(LogFudoSample, Warning, TEXT("%s: the box is rotated, but it is filled as if it were not"), *GetName());
    }

    // The columns of the cells whose centers are inside the box on X and Y.
    // Z is replaced with the height of one cell, which always has the center of one cell in it, since only X and Y are used
    const FFudoGridSpace space = terrain->GetSpace();
    const double cellSize = UFudoGridLibrary::GetCellSize(space);
    const FBox box = FBox::BuildAABB(WaterBox->GetComponentLocation(), WaterBox->GetScaledBoxExtent());
    const FBox columnsBox(FVector(box.Min.X, box.Min.Y, 0.0), FVector(box.Max.X, box.Max.Y, cellSize));
    FIntVector min;
    FIntVector max;
    if (!UFudoGridLibrary::BoxToCells(space, columnsBox, min, max))
    {
        UE_LOG(LogFudoSample, Warning, TEXT("%s: the box is thinner than a cell on X or Y, so no water is added"), *GetName());
        return;
    }

    constexpr double CubicCentimetersPerCubicMeter = 1.0e6;
    const float volume = static_cast<float>(cellSize * cellSize * box.GetSize().Z / CubicCentimetersPerCubicMeter);
    if (volume <= 0.0f)
    {
        return;
    }
    // The height of the location is not used: the water goes on top of the ground of the column
    for (int32 y = min.Y; y <= max.Y; ++y)
    {
        for (int32 x = min.X; x <= max.X; ++x)
        {
            water->EnqueueAdd(UFudoGridLibrary::CellToLocation(space, FIntVector(x, y, min.Z)), volume);
        }
    }
}
