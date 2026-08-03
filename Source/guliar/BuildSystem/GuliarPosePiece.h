#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GuliarPosePiece.generated.h"

class UStaticMeshComponent;

UCLASS()
class GULIAR_API AGuliarPosePiece : public AActor
{
	GENERATED_BODY()

public:
	AGuliarPosePiece();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	void InitializePiece(const FString& InOwnerPlayerId, int32 InRoomIndex, FName InPoseId, FName InColorId, bool bInLocked);

	UFUNCTION(BlueprintPure, Category="Piece")
	const FString& GetOwnerPlayerId() const { return OwnerPlayerId; }

protected:
	UFUNCTION()
	void OnRep_PieceVisualState();

private:
	void ApplyDebugVisuals();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Piece", meta=(AllowPrivateAccess="true"))
	TObjectPtr<USceneComponent> SceneRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Piece", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UStaticMeshComponent> MeshComponent;

	UPROPERTY(ReplicatedUsing=OnRep_PieceVisualState, BlueprintReadOnly, Category="Piece", meta=(AllowPrivateAccess="true"))
	FGuid PieceId;

	UPROPERTY(ReplicatedUsing=OnRep_PieceVisualState, BlueprintReadOnly, Category="Piece", meta=(AllowPrivateAccess="true"))
	FString OwnerPlayerId;

	UPROPERTY(ReplicatedUsing=OnRep_PieceVisualState, BlueprintReadOnly, Category="Piece", meta=(AllowPrivateAccess="true"))
	int32 RoomIndex = INDEX_NONE;

	UPROPERTY(ReplicatedUsing=OnRep_PieceVisualState, BlueprintReadOnly, Category="Piece", meta=(AllowPrivateAccess="true"))
	FName PoseId = TEXT("Standing");

	UPROPERTY(ReplicatedUsing=OnRep_PieceVisualState, BlueprintReadOnly, Category="Piece", meta=(AllowPrivateAccess="true"))
	FName ColorId = TEXT("Default");

	UPROPERTY(ReplicatedUsing=OnRep_PieceVisualState, BlueprintReadOnly, Category="Piece", meta=(AllowPrivateAccess="true"))
	bool bLocked = false;
};
