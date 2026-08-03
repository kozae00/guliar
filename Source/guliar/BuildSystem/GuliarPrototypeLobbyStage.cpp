#include "BuildSystem/GuliarPrototypeLobbyStage.h"

#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Engine/CollisionProfile.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

AGuliarPrototypeLobbyStage::AGuliarPrototypeLobbyStage()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMeshFinder(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMeshFinder.Succeeded())
	{
		CubeMesh = CubeMeshFinder.Object;
	}

	FloorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FloorMesh"));
	FloorMesh->SetupAttachment(SceneRoot);
	FloorMesh->SetRelativeLocation(FVector(0.0f, 0.0f, -60.0f));
	FloorMesh->SetRelativeScale3D(FVector(16.0f, 16.0f, 1.0f));
	ConfigurePanelMesh(FloorMesh, FLinearColor(0.14f, 0.16f, 0.20f));

	BackWallMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BackWallMesh"));
	BackWallMesh->SetupAttachment(SceneRoot);
	BackWallMesh->SetRelativeLocation(FVector(0.0f, 1600.0f, 700.0f));
	BackWallMesh->SetRelativeRotation(FRotator(0.0f, 0.0f, 0.0f));
	BackWallMesh->SetRelativeScale3D(FVector(16.0f, 1.0f, 8.0f));
	ConfigurePanelMesh(BackWallMesh, FLinearColor(0.10f, 0.12f, 0.16f));

	LeftWallMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LeftWallMesh"));
	LeftWallMesh->SetupAttachment(SceneRoot);
	LeftWallMesh->SetRelativeLocation(FVector(-1600.0f, 0.0f, 700.0f));
	LeftWallMesh->SetRelativeScale3D(FVector(1.0f, 16.0f, 8.0f));
	ConfigurePanelMesh(LeftWallMesh, FLinearColor(0.11f, 0.13f, 0.18f));

	RightWallMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RightWallMesh"));
	RightWallMesh->SetupAttachment(SceneRoot);
	RightWallMesh->SetRelativeLocation(FVector(1600.0f, 0.0f, 700.0f));
	RightWallMesh->SetRelativeScale3D(FVector(1.0f, 16.0f, 8.0f));
	ConfigurePanelMesh(RightWallMesh, FLinearColor(0.11f, 0.13f, 0.18f));

	PlatformMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PlatformMesh"));
	PlatformMesh->SetupAttachment(SceneRoot);
	PlatformMesh->SetRelativeLocation(FVector(0.0f, 350.0f, 20.0f));
	PlatformMesh->SetRelativeScale3D(FVector(4.0f, 2.5f, 0.35f));
	ConfigurePanelMesh(PlatformMesh, FLinearColor(0.75f, 0.28f, 0.18f));

	TitleText = CreateDefaultSubobject<UTextRenderComponent>(TEXT("TitleText"));
	TitleText->SetupAttachment(SceneRoot);
	TitleText->SetRelativeLocation(FVector(0.0f, 1540.0f, 1220.0f));
	TitleText->SetRelativeRotation(FRotator(0.0f, 180.0f, 0.0f));
	TitleText->SetHorizontalAlignment(EHorizTextAligment::EHTA_Center);
	TitleText->SetWorldSize(160.0f);
	TitleText->SetText(FText::FromString(TEXT("MECHALIAR LOBBY")));
	TitleText->SetTextRenderColor(FColor(242, 236, 224));

	SubtitleText = CreateDefaultSubobject<UTextRenderComponent>(TEXT("SubtitleText"));
	SubtitleText->SetupAttachment(SceneRoot);
	SubtitleText->SetRelativeLocation(FVector(0.0f, 1540.0f, 980.0f));
	SubtitleText->SetRelativeRotation(FRotator(0.0f, 180.0f, 0.0f));
	SubtitleText->SetHorizontalAlignment(EHorizTextAligment::EHTA_Center);
	SubtitleText->SetWorldSize(72.0f);
	SubtitleText->SetText(FText::FromString(TEXT("Prototype Stage")));
	SubtitleText->SetTextRenderColor(FColor(187, 193, 205));

	FillLightLeft = CreateDefaultSubobject<UPointLightComponent>(TEXT("FillLightLeft"));
	FillLightLeft->SetupAttachment(SceneRoot);
	FillLightLeft->SetRelativeLocation(FVector(-700.0f, 300.0f, 700.0f));
	FillLightLeft->SetIntensity(14000.0f);
	FillLightLeft->SetLightColor(FColor(255, 214, 184));
	FillLightLeft->bUseInverseSquaredFalloff = false;
	FillLightLeft->SetAttenuationRadius(2800.0f);

	FillLightRight = CreateDefaultSubobject<UPointLightComponent>(TEXT("FillLightRight"));
	FillLightRight->SetupAttachment(SceneRoot);
	FillLightRight->SetRelativeLocation(FVector(700.0f, 300.0f, 700.0f));
	FillLightRight->SetIntensity(12000.0f);
	FillLightRight->SetLightColor(FColor(172, 212, 255));
	FillLightRight->bUseInverseSquaredFalloff = false;
	FillLightRight->SetAttenuationRadius(2800.0f);
}

void AGuliarPrototypeLobbyStage::CreateWall(
	const TCHAR* ComponentName,
	const FVector& RelativeLocation,
	const FRotator& RelativeRotation,
	const FVector& RelativeScale)
{
}

void AGuliarPrototypeLobbyStage::ConfigurePanelMesh(UStaticMeshComponent* MeshComponent, const FLinearColor& Color) const
{
	if (!MeshComponent)
	{
		return;
	}

	MeshComponent->SetStaticMesh(CubeMesh);
	MeshComponent->SetCollisionProfileName(UCollisionProfile::BlockAll_ProfileName);
	MeshComponent->SetMobility(EComponentMobility::Static);

	if (UMaterialInstanceDynamic* DynamicMaterial = MeshComponent->CreateAndSetMaterialInstanceDynamic(0))
	{
		DynamicMaterial->SetVectorParameterValue(TEXT("Color"), Color);
	}
}
