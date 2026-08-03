#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Lobby/GuliarLobbyTypes.h"
#include "GuliarLobbyGameMode.generated.h"

class AGuliarLobbyPlayerController;
class AGuliarLobbyGameState;
class AGuliarPlayerState;
class UGuliarDeveloperSettings;

UCLASS()
class GULIAR_API AGuliarLobbyGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AGuliarLobbyGameMode();

	void HandleReadyRequest(AGuliarLobbyPlayerController* RequestingController, bool bInReady);
	void HandleDisplayNameRequest(AGuliarLobbyPlayerController* RequestingController, const FString& InDisplayName);
	void HandleStartMatchRequest(AGuliarLobbyPlayerController* RequestingController);

	virtual void BeginPlay() override;
	virtual void PostLogin(APlayerController* NewPlayer) override;
	virtual void Logout(AController* Exiting) override;

protected:
	UFUNCTION(BlueprintCallable, Category="Lobby")
	bool CanStartLobbyMatch() const;

	UFUNCTION(BlueprintCallable, Category="Lobby")
	bool IsDevelopmentStartOverrideEnabled() const;

	UFUNCTION(BlueprintCallable, Category="Lobby")
	void RefreshLobbyState();

private:
	void EnsurePrototypeLobbyStage();
	void AssignHostIfNeeded();
	FString BuildDefaultDisplayName(const AGuliarPlayerState* GuliarPlayerState) const;
	FText BuildLobbyStatusText() const;
	TArray<FGuliarLobbyPlayerInfo> BuildLobbyPlayerList() const;
	FString FindCurrentHostPlayerId() const;
	void SendLobbyMessage(AGuliarLobbyPlayerController* TargetController, const FText& Message) const;
	void TravelToGameMap();

	const UGuliarDeveloperSettings* GetDeveloperSettings() const;
	AGuliarLobbyGameState* GetGuliarLobbyGameState() const;
};
