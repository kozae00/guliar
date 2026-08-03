#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "Lobby/GuliarLobbyTypes.h"
#include "GuliarLobbyGameState.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FGuliarLobbyUpdated);

UCLASS()
class GULIAR_API AGuliarLobbyGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	AGuliarLobbyGameState();

	UPROPERTY(BlueprintAssignable)
	FGuliarLobbyUpdated OnLobbyUpdated;

	UFUNCTION(BlueprintPure, Category="Lobby")
	const TArray<FGuliarLobbyPlayerInfo>& GetLobbyPlayers() const { return LobbyPlayers; }

	UFUNCTION(BlueprintPure, Category="Lobby")
	int32 GetConnectedPlayerCount() const { return ConnectedPlayerCount; }

	UFUNCTION(BlueprintPure, Category="Lobby")
	int32 GetReadyPlayerCount() const { return ReadyPlayerCount; }

	UFUNCTION(BlueprintPure, Category="Lobby")
	bool CanStartMatch() const { return bCanStartMatch; }

	UFUNCTION(BlueprintPure, Category="Lobby")
	const FString& GetHostPlayerId() const { return HostPlayerId; }

	UFUNCTION(BlueprintPure, Category="Lobby")
	const FText& GetLobbyStatusText() const { return LobbyStatusText; }

	void ApplyLobbySnapshot(const TArray<FGuliarLobbyPlayerInfo>& InPlayers, const FString& InHostPlayerId, bool bInCanStartMatch, const FText& InStatusText);

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

protected:
	UFUNCTION()
	void OnRep_LobbyPlayers();

	UFUNCTION()
	void OnRep_HostPlayerId();

	UFUNCTION()
	void OnRep_ReadyPlayerCount();

	UFUNCTION()
	void OnRep_ConnectedPlayerCount();

	UFUNCTION()
	void OnRep_CanStartMatch();

	UFUNCTION()
	void OnRep_LobbyStatusText();

private:
	void BroadcastLobbyUpdated();

	UPROPERTY(ReplicatedUsing=OnRep_LobbyPlayers, BlueprintReadOnly, Category="Lobby", meta=(AllowPrivateAccess="true"))
	TArray<FGuliarLobbyPlayerInfo> LobbyPlayers;

	UPROPERTY(ReplicatedUsing=OnRep_HostPlayerId, BlueprintReadOnly, Category="Lobby", meta=(AllowPrivateAccess="true"))
	FString HostPlayerId;

	UPROPERTY(ReplicatedUsing=OnRep_ReadyPlayerCount, BlueprintReadOnly, Category="Lobby", meta=(AllowPrivateAccess="true"))
	int32 ReadyPlayerCount = 0;

	UPROPERTY(ReplicatedUsing=OnRep_ConnectedPlayerCount, BlueprintReadOnly, Category="Lobby", meta=(AllowPrivateAccess="true"))
	int32 ConnectedPlayerCount = 0;

	UPROPERTY(ReplicatedUsing=OnRep_CanStartMatch, BlueprintReadOnly, Category="Lobby", meta=(AllowPrivateAccess="true"))
	bool bCanStartMatch = false;

	UPROPERTY(ReplicatedUsing=OnRep_LobbyStatusText, BlueprintReadOnly, Category="Lobby", meta=(AllowPrivateAccess="true"))
	FText LobbyStatusText;
};
