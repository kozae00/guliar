#pragma once

#include "CoreMinimal.h"
#include "GuliarLobbyTypes.generated.h"

USTRUCT(BlueprintType)
struct GULIAR_API FGuliarLobbyPlayerInfo
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	FString PlayerId;

	UPROPERTY(BlueprintReadOnly)
	FString DisplayName;

	UPROPERTY(BlueprintReadOnly)
	bool bIsHost = false;

	UPROPERTY(BlueprintReadOnly)
	bool bIsReady = false;
};
