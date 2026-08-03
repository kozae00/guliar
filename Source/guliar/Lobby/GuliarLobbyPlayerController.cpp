#include "Lobby/GuliarLobbyPlayerController.h"

#include "GameFlow/GuliarRoundGameMode.h"
#include "Lobby/GuliarPlayerState.h"
#include "Lobby/GuliarLobbyGameMode.h"

AGuliarLobbyPlayerController::AGuliarLobbyPlayerController()
{
	bReplicates = true;
}

void AGuliarLobbyPlayerController::RequestSetReady(bool bInReady)
{
	ServerSetReady(bInReady);
}

void AGuliarLobbyPlayerController::RequestSetDisplayName(const FString& InDisplayName)
{
	ServerSetDisplayName(InDisplayName);
}

void AGuliarLobbyPlayerController::RequestStartLobbyGame()
{
	ServerRequestStartLobbyGame();
}

void AGuliarLobbyPlayerController::RequestSpawnDebugPiece(const FGuliarPieceSpawnRequest& SpawnRequest)
{
	ServerSpawnDebugPiece(SpawnRequest);
}

bool AGuliarLobbyPlayerController::IsLocalLobbyHost() const
{
	const AGuliarPlayerState* GuliarPlayerState = GetPlayerState<AGuliarPlayerState>();
	return IsValid(GuliarPlayerState) && GuliarPlayerState->IsLobbyHost();
}

void AGuliarLobbyPlayerController::ClientReceiveLobbyMessage_Implementation(const FText& Message)
{
	OnLobbyMessageReceived.Broadcast(Message);
}

void AGuliarLobbyPlayerController::ClientReceivePersonalWord_Implementation(const FString& InPersonalWord, FName InPairId, const FString& InCategory)
{
	PersonalWord = InPersonalWord;
	PersonalWordPairId = InPairId;
	PersonalWordCategory = InCategory;
	OnPersonalWordReceived.Broadcast(PersonalWord, PersonalWordPairId, PersonalWordCategory);
}

void AGuliarLobbyPlayerController::ServerSetReady_Implementation(bool bInReady)
{
	if (AGuliarLobbyGameMode* LobbyGameMode = GetWorld()->GetAuthGameMode<AGuliarLobbyGameMode>())
	{
		LobbyGameMode->HandleReadyRequest(this, bInReady);
	}
}

void AGuliarLobbyPlayerController::ServerSetDisplayName_Implementation(const FString& InDisplayName)
{
	if (AGuliarLobbyGameMode* LobbyGameMode = GetWorld()->GetAuthGameMode<AGuliarLobbyGameMode>())
	{
		LobbyGameMode->HandleDisplayNameRequest(this, InDisplayName);
	}
}

void AGuliarLobbyPlayerController::ServerRequestStartLobbyGame_Implementation()
{
	if (AGuliarLobbyGameMode* LobbyGameMode = GetWorld()->GetAuthGameMode<AGuliarLobbyGameMode>())
	{
		LobbyGameMode->HandleStartMatchRequest(this);
	}
}

void AGuliarLobbyPlayerController::ServerSpawnDebugPiece_Implementation(const FGuliarPieceSpawnRequest& SpawnRequest)
{
	if (AGuliarRoundGameMode* RoundGameMode = GetWorld()->GetAuthGameMode<AGuliarRoundGameMode>())
	{
		RoundGameMode->HandleSpawnDebugPieceRequest(this, SpawnRequest);
	}
}
