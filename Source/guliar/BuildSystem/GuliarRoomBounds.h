#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GuliarRoomBounds.generated.h"

class UBoxComponent;

UCLASS()
class GULIAR_API AGuliarRoomBounds : public AActor
{
	GENERATED_BODY()

public:
	AGuliarRoomBounds();

	UFUNCTION(BlueprintPure, Category="Room")
	int32 GetRoomIndex() const { return RoomIndex; }

	UFUNCTION(BlueprintCallable, Category="Room")
	void SetRoomIndex(int32 InRoomIndex);

	UFUNCTION(BlueprintPure, Category="Room")
	bool IsLocationInsideRoom(const FVector& WorldLocation) const;

	UFUNCTION(BlueprintPure, Category="Room")
	FVector ClampLocationToRoom(const FVector& WorldLocation) const;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Room")
	TObjectPtr<USceneComponent> SceneRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Room")
	TObjectPtr<UBoxComponent> BoundsComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Room")
	int32 RoomIndex = INDEX_NONE;
};
