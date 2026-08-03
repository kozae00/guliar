#include "BuildSystem/GuliarRoomBounds.h"

#include "Components/BoxComponent.h"

AGuliarRoomBounds::AGuliarRoomBounds()
{
	PrimaryActorTick.bCanEverTick = false;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	BoundsComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("Bounds"));
	BoundsComponent->SetupAttachment(SceneRoot);
	BoundsComponent->SetBoxExtent(FVector(1000.0f, 1000.0f, 600.0f));
	BoundsComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	BoundsComponent->SetHiddenInGame(false);
	BoundsComponent->ShapeColor = FColor::Cyan;
}

void AGuliarRoomBounds::SetRoomIndex(int32 InRoomIndex)
{
	RoomIndex = InRoomIndex;
	SetActorLabel(FString::Printf(TEXT("RB_Room_%02d"), RoomIndex));
}

bool AGuliarRoomBounds::IsLocationInsideRoom(const FVector& WorldLocation) const
{
	const FTransform BoxTransform = BoundsComponent->GetComponentTransform();
	const FVector LocalLocation = BoxTransform.InverseTransformPosition(WorldLocation);
	const FVector Extent = BoundsComponent->GetUnscaledBoxExtent();

	return FMath::Abs(LocalLocation.X) <= Extent.X
		&& FMath::Abs(LocalLocation.Y) <= Extent.Y
		&& FMath::Abs(LocalLocation.Z) <= Extent.Z;
}

FVector AGuliarRoomBounds::ClampLocationToRoom(const FVector& WorldLocation) const
{
	const FTransform BoxTransform = BoundsComponent->GetComponentTransform();
	const FVector LocalLocation = BoxTransform.InverseTransformPosition(WorldLocation);
	const FVector Extent = BoundsComponent->GetUnscaledBoxExtent();

	const FVector ClampedLocal(
		FMath::Clamp(LocalLocation.X, -Extent.X, Extent.X),
		FMath::Clamp(LocalLocation.Y, -Extent.Y, Extent.Y),
		FMath::Clamp(LocalLocation.Z, -Extent.Z, Extent.Z));

	return BoxTransform.TransformPosition(ClampedLocal);
}
