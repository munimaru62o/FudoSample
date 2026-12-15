// Copyright (c) 2026 munimaru62o
// See the LICENSE file for the license terms.

#include "FudoSamplePlayerController.h"

#include "Components/InputComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/World.h"
#include "FudoGridLibrary.h"
#include "FudoWorldSubsystem.h"
#include "InputCoreTypes.h"

AFudoSamplePlayerController::AFudoSamplePlayerController()
{
    // Ticks only to outline the picked cell
    PrimaryActorTick.bCanEverTick = true;
}

void AFudoSamplePlayerController::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

#if ENABLE_DRAW_DEBUG
    const UFudoWorldSubsystem* subsystem = FindFudoWorld();
    FIntVector hitCell;
    FIntVector cellBefore;
    if (subsystem != nullptr && TraceView(*subsystem, hitCell, cellBefore))
    {
        const FFudoGridSpace space = subsystem->GetTerrainSpace();
        const double halfCell = UFudoGridLibrary::GetCellSize(space) / 2.0;
        // Slightly larger than the cell, so the outline is not hidden inside the cube of the terrain view
        constexpr double OutlineScale = 1.02;
        DrawDebugBox(GetWorld(), UFudoGridLibrary::CellToLocation(space, hitCell), FVector(halfCell * OutlineScale), FColor::Yellow);
    }
#endif
}

void AFudoSamplePlayerController::SetupInputComponent()
{
    Super::SetupInputComponent();

    // Keys bound in code, so the sample needs no input assets
    InputComponent->BindKey(EKeys::LeftMouseButton, IE_Pressed, this, &AFudoSamplePlayerController::Dig);
    InputComponent->BindKey(EKeys::RightMouseButton, IE_Pressed, this, &AFudoSamplePlayerController::Place);
}

void AFudoSamplePlayerController::Dig()
{
    UFudoWorldSubsystem* subsystem = FindFudoWorld();
    FIntVector hitCell;
    FIntVector cellBefore;
    if (subsystem != nullptr && TraceView(*subsystem, hitCell, cellBefore))
    {
        subsystem->EnqueueSetMaterial(hitCell, UFudoWorldSubsystem::EmptyMaterialId);
    }
}

void AFudoSamplePlayerController::Place()
{
    UFudoWorldSubsystem* subsystem = FindFudoWorld();
    FIntVector hitCell;
    FIntVector cellBefore;
    // The cell before is the hit cell itself when the camera is inside a filled cell, and then nothing is placed
    if (subsystem != nullptr && TraceView(*subsystem, hitCell, cellBefore) && cellBefore != hitCell)
    {
        subsystem->EnqueueSetMaterial(cellBefore, PlaceMaterialId);
    }
}

UFudoWorldSubsystem* AFudoSamplePlayerController::FindFudoWorld() const
{
    UFudoWorldSubsystem* subsystem = GetWorld()->GetSubsystem<UFudoWorldSubsystem>();
    return subsystem != nullptr && subsystem->HasFudoWorld() ? subsystem : nullptr;
}

bool AFudoSamplePlayerController::TraceView(const UFudoWorldSubsystem& subsystem, FIntVector& outHitCell, FIntVector& outCellBefore) const
{
    FVector location;
    FRotator rotation;
    GetPlayerViewPoint(location, rotation);
    return subsystem.TraceTerrain(location, location + rotation.Vector() * TraceDistance, outHitCell, outCellBefore);
}
