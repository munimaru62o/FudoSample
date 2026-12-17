// Copyright (c) 2026 munimaru62o
// See the LICENSE file for the license terms.

#include "FudoSampleSetup.h"

#include "Components/BoxComponent.h"
#include "Engine/World.h"
#include "FudoSampleLog.h"
#include "Grid/FudoGridLibrary.h"
#include "World/FudoTerrain.h"
#include "World/FudoWorldSubsystem.h"

// The Fudo plugin's debug module is left out of shipping builds
#if !UE_BUILD_SHIPPING
    #include "FudoDebugSubsystem.h"
#endif

namespace
{
/** The half size of a new box, in centimeters: 16 m x 16 m x 2 m, or 32 x 32 x 4 cells of 0.5 m. */
const FVector DefaultFillExtent(800.0, 800.0, 100.0);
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
    // Set even when false, since the editor keeps the values of the last play
    UFudoDebugSubsystem::SetShowTerrain(bShowTerrain);
    UFudoDebugSubsystem::SetShowWater(bShowWater);
#endif

    // The Fudo world is created before the actors begin play
    const UFudoWorldSubsystem* subsystem = GetWorld()->GetSubsystem<UFudoWorldSubsystem>();
    UFudoTerrain* terrain = subsystem != nullptr ? subsystem->GetTerrain() : nullptr;
    if (terrain == nullptr)
    {
        UE_LOG(LogFudoSample, Warning, TEXT("%s: there is no Fudo world to fill"), *GetName());
        return;
    }
    if (!FillBox->GetComponentRotation().IsNearlyZero())
    {
        UE_LOG(LogFudoSample, Warning, TEXT("%s: the box is rotated, but it is filled as if it were not"), *GetName());
    }

    // The cells whose centers are inside the box
    const FBox box = FBox::BuildAABB(FillBox->GetComponentLocation(), FillBox->GetScaledBoxExtent());
    FIntVector min;
    FIntVector max;
    if (!UFudoGridLibrary::BoxToCells(terrain->GetSpace(), box, min, max))
    {
        UE_LOG(LogFudoSample, Warning, TEXT("%s: the box is thinner than a cell on an axis, so no cell is filled"), *GetName());
        return;
    }
    terrain->EnqueueFillBox(min, max, FillMaterialId);
}
