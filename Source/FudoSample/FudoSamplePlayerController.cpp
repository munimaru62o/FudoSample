// Copyright (c) 2026 munimaru62o
// See the LICENSE file for the license terms.

#include "FudoSamplePlayerController.h"

#include "Components/InputComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/World.h"
#include "FudoGridLibrary.h"
#include "FudoTerrain.h"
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
    const UFudoTerrain* terrain = FindTerrain();
    FIntVector hitCell;
    FIntVector cellBefore;
    if (terrain != nullptr && TraceView(*terrain, hitCell, cellBefore))
    {
        const FFudoGridSpace space = terrain->GetSpace();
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
    UFudoTerrain* terrain = FindTerrain();
    FIntVector hitCell;
    FIntVector cellBefore;
    if (terrain != nullptr && TraceView(*terrain, hitCell, cellBefore))
    {
        terrain->EnqueueSetMaterial(hitCell, UFudoTerrain::EmptyMaterialId);
    }
}

void AFudoSamplePlayerController::Place()
{
    UFudoTerrain* terrain = FindTerrain();
    FIntVector hitCell;
    FIntVector cellBefore;
    // The cell before is the hit cell itself when the camera is inside a filled cell, and then nothing is placed
    if (terrain != nullptr && TraceView(*terrain, hitCell, cellBefore) && cellBefore != hitCell)
    {
        terrain->EnqueueSetMaterial(cellBefore, PlaceMaterialId);
    }
}

UFudoTerrain* AFudoSamplePlayerController::FindTerrain() const
{
    const UFudoWorldSubsystem* subsystem = GetWorld()->GetSubsystem<UFudoWorldSubsystem>();
    return subsystem != nullptr ? subsystem->GetTerrain() : nullptr;
}

bool AFudoSamplePlayerController::TraceView(const UFudoTerrain& terrain, FIntVector& outHitCell, FIntVector& outCellBefore) const
{
    FVector location;
    FRotator rotation;
    GetPlayerViewPoint(location, rotation);
    return terrain.Trace(location, location + rotation.Vector() * TraceDistance, outHitCell, outCellBefore);
}
