// Copyright (c) 2026 munimaru62o
// See the LICENSE file for the license terms.

#include "FudoSampleWaterSetup.h"

#include "Engine/World.h"
#include "FudoSampleLog.h"
#include "Grid/FudoGridLibrary.h"
#include "TimerManager.h"
#include "World/FudoTerrain.h"
#include "World/FudoWater.h"
#include "World/FudoWorldSubsystem.h"

// The Fudo plugin's debug module is left out of shipping builds
#if !UE_BUILD_SHIPPING
    #include "FudoDebugSubsystem.h"
#endif

namespace
{
// Heights in cells from the bottom of the box. Each is where the ground ends and the first empty cell is

constexpr int32 PitGroundTop = 1;
constexpr int32 LowGroundTop = 3;
constexpr int32 PoolGroundTop = 5;
constexpr int32 RockTop = 6;

/** The smallest box that the layout fits in, in cells. */
const FIntVector MinLayoutSize(16, 16, 8);
} // namespace

void AFudoSampleWaterSetup::BeginPlay()
{
    Super::BeginPlay();

#if !UE_BUILD_SHIPPING
    // Set even when false, since the editor keeps the values of the last play
    UFudoDebugSubsystem::SetShowTerrain(bShowDebugViews);
    UFudoDebugSubsystem::SetShowWater(bShowDebugViews);
#endif

    // The Fudo world is created before the actors begin play, with the water in this actor's box
    const UFudoWorldSubsystem* subsystem = GetWorld()->GetSubsystem<UFudoWorldSubsystem>();
    UFudoWater* water = subsystem != nullptr ? subsystem->GetWater() : nullptr;
    UFudoTerrain* terrain = FindTerrain();
    if (terrain == nullptr || water == nullptr)
    {
        UE_LOG(LogFudoSample, Warning, TEXT("%s: there is no Fudo world to set up"), *GetName());
        return;
    }

    FIntVector lastCell;
    const bool hasCells = UFudoGridLibrary::BoxToCells(terrain->GetSpace(), GetBox(), FirstCell, lastCell);
    Size = lastCell - FirstCell + FIntVector(1, 1, 1);
    if (!hasCells || Size.X < MinLayoutSize.X || Size.Y < MinLayoutSize.Y || Size.Z < MinLayoutSize.Z)
    {
        UE_LOG(LogFudoSample, Warning, TEXT("%s: the box is smaller than %s terrain cells"), *GetName(), *MinLayoutSize.ToString());
        return;
    }

    // A step applies the edits of the terrain before the water, so the water is put on the finished ground
    BuildTerrain(*terrain);
    FillPool(*terrain, *water);
    if (DamOpenSeconds > 0.0f)
    {
        FTimerHandle timer;
        GetWorldTimerManager().SetTimer(timer, this, &AFudoSampleWaterSetup::OpenDam, DamOpenSeconds);
    }
}

void AFudoSampleWaterSetup::BuildTerrain(UFudoTerrain& terrain) const
{
    const int32 damX = GetDamX();
    const FIntVector last = Size - FIntVector(1, 1, 1);

    // One solid block, then everything inside the outer wall is dug out of it
    FillCells(terrain, FIntVector::ZeroValue, last, GroundMaterialId);
    FillCells(terrain, FIntVector(1, 1, PoolGroundTop), FIntVector(damX - 1, last.Y - 1, last.Z), UFudoTerrain::EmptyMaterialId);
    FillCells(terrain, FIntVector(damX + 1, 1, LowGroundTop), FIntVector(last.X - 1, last.Y - 1, last.Z), UFudoTerrain::EmptyMaterialId);
    FillCells(terrain,
        FIntVector(Size.X * 3 / 4, Size.Y / 4, PitGroundTop),
        FIntVector(Size.X * 7 / 8, Size.Y * 3 / 4 - 1, LowGroundTop - 1),
        UFudoTerrain::EmptyMaterialId);

    // The middle rock is in front of the gap of the dam, behind the other two
    const FIntVector rocks[] = {
        FIntVector(Size.X * 9 / 16, Size.Y * 3 / 8, LowGroundTop),
        FIntVector(Size.X * 5 / 8, Size.Y / 2 - 1, LowGroundTop),
        FIntVector(Size.X * 9 / 16, Size.Y * 5 / 8, LowGroundTop),
    };
    for (const FIntVector& rock : rocks)
    {
        FillCells(terrain, rock, FIntVector(rock.X + 1, rock.Y + 1, RockTop - 1), GroundMaterialId);
    }
}

void AFudoSampleWaterSetup::FillPool(const UFudoTerrain& terrain, UFudoWater& water) const
{
    constexpr double CubicCentimetersPerCubicMeter = 1.0e6;
    const FFudoGridSpace space = terrain.GetSpace();
    const double cellSize = UFudoGridLibrary::GetCellSize(space);
    const float volume = static_cast<float>(cellSize * cellSize * PoolDepth / CubicCentimetersPerCubicMeter);
    if (volume <= 0.0f)
    {
        return;
    }
    // Spread evenly over the pool, so the water is calm from the start
    for (int32 y = 1; y < Size.Y - 1; ++y)
    {
        for (int32 x = 1; x < GetDamX(); ++x)
        {
            water.EnqueueAdd(UFudoGridLibrary::CellToLocation(space, FirstCell + FIntVector(x, y, PoolGroundTop)), volume);
        }
    }
}

void AFudoSampleWaterSetup::OpenDam()
{
    UFudoTerrain* terrain = FindTerrain();
    if (terrain == nullptr)
    {
        return;
    }
    constexpr int32 HalfGapWidth = 3;
    FillCells(*terrain,
        FIntVector(GetDamX(), Size.Y / 2 - HalfGapWidth, PoolGroundTop),
        FIntVector(GetDamX(), Size.Y / 2 + HalfGapWidth - 1, Size.Z - 1),
        UFudoTerrain::EmptyMaterialId);
}

void AFudoSampleWaterSetup::FillCells(UFudoTerrain& terrain, const FIntVector& min, const FIntVector& max, int32 materialId) const
{
    terrain.EnqueueFillBox(FirstCell + min, FirstCell + max, materialId);
}

UFudoTerrain* AFudoSampleWaterSetup::FindTerrain() const
{
    const UFudoWorldSubsystem* subsystem = GetWorld()->GetSubsystem<UFudoWorldSubsystem>();
    return subsystem != nullptr ? subsystem->GetTerrain() : nullptr;
}
