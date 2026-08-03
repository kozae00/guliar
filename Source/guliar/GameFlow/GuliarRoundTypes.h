#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "GuliarRoundTypes.generated.h"

UENUM(BlueprintType)
enum class EGuliarRoundPhase : uint8
{
	Lobby,
	RoleReveal,
	Build,
	Showcase,
	Discussion,
	Vote,
	Result
};

USTRUCT(BlueprintType)
struct GULIAR_API FGuliarWordPairRow : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FName PairId;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString Category;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString NormalWord;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString LiarWord;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString Difficulty;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 MinPlayers = 4;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bEnabled = true;
};
