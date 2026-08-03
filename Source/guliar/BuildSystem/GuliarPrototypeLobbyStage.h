#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GuliarPrototypeLobbyStage.generated.h"

class UPointLightComponent;
class UStaticMesh;
class UStaticMeshComponent;
class UTextRenderComponent;

UCLASS()
class GULIAR_API AGuliarPrototypeLobbyStage : public AActor
{
	GENERATED_BODY()

public:
	AGuliarPrototypeLobbyStage();

protected:
	void CreateWall(
		const TCHAR* ComponentName,
		const FVector& RelativeLocation,
		const FRotator& RelativeRotation,
		const FVector& RelativeScale);

	void ConfigurePanelMesh(UStaticMeshComponent* MeshComponent, const FLinearColor& Color) const;

	UPROPERTY(VisibleAnywhere, Category="Stage")
	TObjectPtr<USceneComponent> SceneRoot;

	UPROPERTY(VisibleAnywhere, Category="Stage")
	TObjectPtr<UStaticMeshComponent> FloorMesh;

	UPROPERTY(VisibleAnywhere, Category="Stage")
	TObjectPtr<UStaticMeshComponent> BackWallMesh;

	UPROPERTY(VisibleAnywhere, Category="Stage")
	TObjectPtr<UStaticMeshComponent> LeftWallMesh;

	UPROPERTY(VisibleAnywhere, Category="Stage")
	TObjectPtr<UStaticMeshComponent> RightWallMesh;

	UPROPERTY(VisibleAnywhere, Category="Stage")
	TObjectPtr<UStaticMeshComponent> PlatformMesh;

	UPROPERTY(VisibleAnywhere, Category="Stage")
	TObjectPtr<UTextRenderComponent> TitleText;

	UPROPERTY(VisibleAnywhere, Category="Stage")
	TObjectPtr<UTextRenderComponent> SubtitleText;

	UPROPERTY(VisibleAnywhere, Category="Stage")
	TObjectPtr<UPointLightComponent> FillLightLeft;

	UPROPERTY(VisibleAnywhere, Category="Stage")
	TObjectPtr<UPointLightComponent> FillLightRight;

	UPROPERTY()
	TObjectPtr<UStaticMesh> CubeMesh;
};
