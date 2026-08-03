#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "UObject/SoftObjectPath.h"
#include "GuliarDeveloperSettings.generated.h"

UCLASS(Config=Game, DefaultConfig, meta=(DisplayName="Guliar Project Settings"))
class GULIAR_API UGuliarDeveloperSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	UGuliarDeveloperSettings();

	virtual FName GetCategoryName() const override;

	UPROPERTY(Config, EditAnywhere, Category="Project")
	FString DesignDocumentPageUrl;

	UPROPERTY(Config, EditAnywhere, Category="Project")
	FString TargetEngineVersion;

	UPROPERTY(Config, EditAnywhere, Category="Project")
	FString DefaultContentRoot;

	UPROPERTY(Config, EditAnywhere, Category="Project")
	int32 RecommendedMinPlayers;

	UPROPERTY(Config, EditAnywhere, Category="Project")
	int32 RecommendedMaxPlayers;

	UPROPERTY(Config, EditAnywhere, Category="Lobby")
	bool bAllowDevelopmentStartWithFewerPlayers;

	UPROPERTY(Config, EditAnywhere, Category="Maps", meta=(AllowedClasses="/Script/Engine.World"))
	FSoftObjectPath LobbyMapPath;

	UPROPERTY(Config, EditAnywhere, Category="Maps", meta=(AllowedClasses="/Script/Engine.World"))
	FSoftObjectPath GameMapPath;

	UPROPERTY(Config, EditAnywhere, Category="Data", meta=(AllowedClasses="/Script/Engine.DataTable"))
	FSoftObjectPath WordPairsTable;

	UPROPERTY(Config, EditAnywhere, Category="Phases")
	float RoleRevealDurationSeconds;

	UPROPERTY(Config, EditAnywhere, Category="Phases")
	float BuildDurationSeconds;

	UPROPERTY(Config, EditAnywhere, Category="Phases")
	float ShowcaseDurationSeconds;

	UPROPERTY(Config, EditAnywhere, Category="Phases")
	float DiscussionDurationSeconds;

	UPROPERTY(Config, EditAnywhere, Category="Phases")
	float VoteDurationSeconds;

	UPROPERTY(Config, EditAnywhere, Category="Phases")
	float ResultDurationSeconds;

	UPROPERTY(Config, EditAnywhere, Category="Build")
	int32 MaxPiecesPerPlayer;

	UPROPERTY(Config, EditAnywhere, Category="Build")
	float MinPieceScale;

	UPROPERTY(Config, EditAnywhere, Category="Build")
	float MaxPieceScale;
};
