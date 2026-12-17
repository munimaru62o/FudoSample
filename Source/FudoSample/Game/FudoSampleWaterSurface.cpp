// Copyright (c) 2026 munimaru62o
// See the LICENSE file for the license terms.

#include "Game/FudoSampleWaterSurface.h"

#include "Components/BoxComponent.h"
#include "Engine/Texture2D.h"
#include "Engine/World.h"
#include "FudoSampleLog.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "ProceduralMeshComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "World/FudoWater.h"
#include "World/FudoWorldSubsystem.h"

namespace
{
/** The texture parameter of the material that gets the surface texture. */
const FName SurfaceTextureParameterName(TEXT("SurfaceTexture"));

/** The scalar parameter of the material that gets the width of a column (cm), for the slope of the water between columns. */
const FName ColumnSizeParameterName(TEXT("ColumnSize"));

/**
 * How far above and below the place of the mesh the water level can be drawn (cm): 1 km.
 * Far more than the levels of the sample. A larger box only makes it harder for the engine to skip drawing the surface.
 */
constexpr double MaxLevelDistance = 100000.0;

/** The most vertices along one side of the mesh. A larger area gets one vertex for every few columns. */
constexpr int32 MaxVerticesPerSide = 1024;
} // namespace

AFudoSampleWaterSurface::AFudoSampleWaterSurface()
{
    PrimaryActorTick.bCanEverTick = false;

    DrawBounds = CreateDefaultSubobject<UBoxComponent>(TEXT("DrawBounds"));
    DrawBounds->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    DrawBounds->SetMobility(EComponentMobility::Movable);
    RootComponent = DrawBounds;

    Surface = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("Surface"));
    Surface->SetupAttachment(DrawBounds);
    Surface->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Surface->SetCastShadow(false);
    Surface->bUseAttachParentBound = true;

    static ConstructorHelpers::FObjectFinder<UMaterialInterface> material(TEXT("/Game/Materials/M_FudoSampleWater.M_FudoSampleWater"));
    Material = material.Object;
}

void AFudoSampleWaterSurface::BeginPlay()
{
    Super::BeginPlay();

    const UFudoWorldSubsystem* subsystem = GetWorld()->GetSubsystem<UFudoWorldSubsystem>();
    UFudoWater* water = subsystem != nullptr ? subsystem->GetWater() : nullptr;
    UTexture2D* texture = water != nullptr ? water->GetSurfaceTexture() : nullptr;
    if (texture == nullptr)
    {
        UE_LOG(LogFudoSample, Warning, TEXT("%s: there is no water to draw"), *GetName());
        return;
    }

    // --- Place ---
    // The actor moves to the middle of the area, so the vertices are relative to it and nothing is rotated or scaled
    const FBox2D bounds = water->GetSurfaceBounds();
    SetActorTransform(FTransform(FVector(bounds.GetCenter(), 0.0)));
    DrawBounds->SetBoxExtent(FVector(bounds.GetExtent(), MaxLevelDistance));

    // --- Vertices ---
    // One for each column (or every few columns), at its center, where the texture has its value
    const FIntPoint columnCounts(texture->GetSizeX(), texture->GetSizeY());
    // Each axis has its own stride, so a long and narrow area keeps its vertices across the narrow side
    const FIntPoint strides(FMath::DivideAndRoundUp(columnCounts.X, MaxVerticesPerSide), FMath::DivideAndRoundUp(columnCounts.Y, MaxVerticesPerSide));
    const FIntPoint vertexCounts(FMath::DivideAndRoundUp(columnCounts.X, strides.X), FMath::DivideAndRoundUp(columnCounts.Y, strides.Y));
    const FVector2D columnSize = bounds.GetSize() / FVector2D(columnCounts);
    TArray<FVector> vertices;
    TArray<FVector> normals;
    TArray<FVector2D> uvs;
    for (int32 y = 0; y < vertexCounts.Y; ++y)
    {
        for (int32 x = 0; x < vertexCounts.X; ++x)
        {
            const FVector2D column(x * strides.X + 0.5, y * strides.Y + 0.5);
            vertices.Emplace(bounds.Min + column * columnSize - bounds.GetCenter(), 0.0);
            normals.Add(FVector::UpVector);
            uvs.Add(column / FVector2D(columnCounts));
        }
    }

    // --- Triangles ---
    // Two for each square between four vertices, facing up
    TArray<int32> triangles;
    for (int32 y = 0; y + 1 < vertexCounts.Y; ++y)
    {
        for (int32 x = 0; x + 1 < vertexCounts.X; ++x)
        {
            const int32 corner = y * vertexCounts.X + x;
            const int32 nextX = corner + 1;
            const int32 nextY = corner + vertexCounts.X;
            triangles.Append({ corner, nextY, nextX, nextX, nextY, nextY + 1 });
        }
    }
    constexpr bool CreatesCollision = false;
    Surface->CreateMeshSection_LinearColor(0, vertices, triangles, normals, uvs, {}, {}, CreatesCollision);

    // --- Material ---
    UMaterialInstanceDynamic* materialInstance = UMaterialInstanceDynamic::Create(Material, this);
    materialInstance->SetTextureParameterValue(SurfaceTextureParameterName, texture);
    materialInstance->SetScalarParameterValue(ColumnSizeParameterName, static_cast<float>(columnSize.X));
    Surface->SetMaterial(0, materialInstance);
}
