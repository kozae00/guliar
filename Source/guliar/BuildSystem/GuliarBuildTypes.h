#pragma once

#include "CoreMinimal.h"
#include "GuliarBuildTypes.generated.h"

USTRUCT(BlueprintType)
struct GULIAR_API FGuliarPieceSpawnRequest
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName PoseId = TEXT("Standing");

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName ColorId = TEXT("Default");

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FTransform SpawnTransform = FTransform::Identity;
};
