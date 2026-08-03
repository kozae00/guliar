#include "BuildSystem/GuliarPosePiece.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Net/UnrealNetwork.h"
#include "UObject/ConstructorHelpers.h"

AGuliarPosePiece::AGuliarPosePiece()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;
	SetReplicateMovement(true);

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	MeshComponent->SetupAttachment(SceneRoot);
	MeshComponent->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CapsuleMesh(TEXT("/Engine/BasicShapes/Capsule.Capsule"));
	if (CapsuleMesh.Succeeded())
	{
		MeshComponent->SetStaticMesh(CapsuleMesh.Object);
	}
}

void AGuliarPosePiece::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AGuliarPosePiece, PieceId);
	DOREPLIFETIME(AGuliarPosePiece, OwnerPlayerId);
	DOREPLIFETIME(AGuliarPosePiece, RoomIndex);
	DOREPLIFETIME(AGuliarPosePiece, PoseId);
	DOREPLIFETIME(AGuliarPosePiece, ColorId);
	DOREPLIFETIME(AGuliarPosePiece, bLocked);
}

void AGuliarPosePiece::InitializePiece(const FString& InOwnerPlayerId, int32 InRoomIndex, FName InPoseId, FName InColorId, bool bInLocked)
{
	PieceId = FGuid::NewGuid();
	OwnerPlayerId = InOwnerPlayerId;
	RoomIndex = InRoomIndex;
	PoseId = InPoseId;
	ColorId = InColorId;
	bLocked = bInLocked;
	OnRep_PieceVisualState();
}

void AGuliarPosePiece::OnRep_PieceVisualState()
{
	ApplyDebugVisuals();
}

void AGuliarPosePiece::ApplyDebugVisuals()
{
	if (!MeshComponent)
	{
		return;
	}

	UMaterialInstanceDynamic* DynamicMaterial = MeshComponent->CreateAndSetMaterialInstanceDynamic(0);
	if (!DynamicMaterial)
	{
		return;
	}

	FLinearColor DebugColor = FLinearColor(0.8f, 0.8f, 0.8f);
	if (ColorId == TEXT("Red"))
	{
		DebugColor = FLinearColor(1.0f, 0.2f, 0.2f);
	}
	else if (ColorId == TEXT("Blue"))
	{
		DebugColor = FLinearColor(0.2f, 0.4f, 1.0f);
	}
	else if (ColorId == TEXT("Green"))
	{
		DebugColor = FLinearColor(0.2f, 1.0f, 0.4f);
	}
	else if (ColorId == TEXT("Yellow"))
	{
		DebugColor = FLinearColor(1.0f, 0.85f, 0.2f);
	}

	DynamicMaterial->SetVectorParameterValue(TEXT("Color"), DebugColor);
}
