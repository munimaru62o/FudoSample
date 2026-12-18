// Copyright (c) 2026 munimaru62o
// See the LICENSE file for the license terms.

#include "Setup/FudoSampleDam.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "FudoSampleLog.h"
#include "Grid/FudoGridLibrary.h"
#include "TimerManager.h"
#include "UObject/ConstructorHelpers.h"
#include "World/FudoTerrain.h"
#include "World/FudoWorldSubsystem.h"

AFudoSampleDam::AFudoSampleDam()
{
    PrimaryActorTick.bCanEverTick = false;

    Gate = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Gate"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    Gate->SetStaticMesh(cube.Object);
    // Static, so the capture turns it into terrain
    Gate->SetMobility(EComponentMobility::Static);
    RootComponent = Gate;
}

void AFudoSampleDam::BeginPlay()
{
    Super::BeginPlay();
    if (OpenSeconds > 0.0f)
    {
        FTimerHandle timer;
        GetWorldTimerManager().SetTimer(timer, this, &AFudoSampleDam::Open, OpenSeconds);
    }
}

void AFudoSampleDam::Open()
{
    const UFudoWorldSubsystem* subsystem = GetWorld()->GetSubsystem<UFudoWorldSubsystem>();
    UFudoTerrain* terrain = subsystem != nullptr ? subsystem->GetTerrain() : nullptr;
    FIntVector min;
    FIntVector max;
    if (terrain != nullptr && UFudoGridLibrary::BoxToCells(terrain->GetSpace(), Gate->Bounds.GetBox(), min, max))
    {
        terrain->EnqueueFillBox(min, max, UFudoTerrain::EmptyMaterialId);
    }
    else
    {
        UE_LOG(LogFudoSample, Warning, TEXT("%s: no terrain cells to empty, so only the mesh is removed"), *GetName());
    }
    Destroy();
}
