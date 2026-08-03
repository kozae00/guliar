#include "Lobby/GuliarLobbyGameState.h"

#include "Net/UnrealNetwork.h"

AGuliarLobbyGameState::AGuliarLobbyGameState()
{
	bReplicates = true;
}

void AGuliarLobbyGameState::ApplyLobbySnapshot(const TArray<FGuliarLobbyPlayerInfo>& InPlayers, const FString& InHostPlayerId, bool bInCanStartMatch, const FText& InStatusText)
{
	LobbyPlayers = InPlayers;
	HostPlayerId = InHostPlayerId;
	ConnectedPlayerCount = LobbyPlayers.Num();

	ReadyPlayerCount = 0;
	for (const FGuliarLobbyPlayerInfo& PlayerInfo : LobbyPlayers)
	{
		if (PlayerInfo.bIsReady)
		{
			++ReadyPlayerCount;
		}
	}

	bCanStartMatch = bInCanStartMatch;
	LobbyStatusText = InStatusText;
	BroadcastLobbyUpdated();
}

void AGuliarLobbyGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AGuliarLobbyGameState, LobbyPlayers);
	DOREPLIFETIME(AGuliarLobbyGameState, HostPlayerId);
	DOREPLIFETIME(AGuliarLobbyGameState, ReadyPlayerCount);
	DOREPLIFETIME(AGuliarLobbyGameState, ConnectedPlayerCount);
	DOREPLIFETIME(AGuliarLobbyGameState, bCanStartMatch);
	DOREPLIFETIME(AGuliarLobbyGameState, LobbyStatusText);
}

void AGuliarLobbyGameState::OnRep_LobbyPlayers()
{
	BroadcastLobbyUpdated();
}

void AGuliarLobbyGameState::OnRep_HostPlayerId()
{
	BroadcastLobbyUpdated();
}

void AGuliarLobbyGameState::OnRep_ReadyPlayerCount()
{
	BroadcastLobbyUpdated();
}

void AGuliarLobbyGameState::OnRep_ConnectedPlayerCount()
{
	BroadcastLobbyUpdated();
}

void AGuliarLobbyGameState::OnRep_CanStartMatch()
{
	BroadcastLobbyUpdated();
}

void AGuliarLobbyGameState::OnRep_LobbyStatusText()
{
	BroadcastLobbyUpdated();
}

void AGuliarLobbyGameState::BroadcastLobbyUpdated()
{
	OnLobbyUpdated.Broadcast();
}
