#include "Lobby/GuliarPlayerState.h"

#include "Net/UnrealNetwork.h"

AGuliarPlayerState::AGuliarPlayerState()
{
	bReplicates = true;
}

void AGuliarPlayerState::SetLobbyDisplayName(const FString& InDisplayName)
{
	const FString SanitizedName = InDisplayName.TrimStartAndEnd().Left(24);
	LobbyDisplayName = SanitizedName.IsEmpty() ? TEXT("Player") : SanitizedName;
	OnRep_LobbyDisplayName();
}

void AGuliarPlayerState::SetLobbyReady(bool bInReady)
{
	bLobbyReady = bInReady;
	OnRep_LobbyReady();
}

void AGuliarPlayerState::SetLobbyHost(bool bInHost)
{
	bLobbyHost = bInHost;
	OnRep_LobbyHost();
}

void AGuliarPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AGuliarPlayerState, LobbyDisplayName);
	DOREPLIFETIME(AGuliarPlayerState, bLobbyReady);
	DOREPLIFETIME(AGuliarPlayerState, bLobbyHost);
	DOREPLIFETIME(AGuliarPlayerState, AssignedRoomIndex);
	DOREPLIFETIME(AGuliarPlayerState, bHasSubmittedBuild);
	DOREPLIFETIME(AGuliarPlayerState, bHasLockedVote);
}

void AGuliarPlayerState::OnRep_LobbyDisplayName()
{
	OnLobbyStateChanged.Broadcast();
}

void AGuliarPlayerState::OnRep_LobbyReady()
{
	OnLobbyStateChanged.Broadcast();
}

void AGuliarPlayerState::OnRep_LobbyHost()
{
	OnLobbyStateChanged.Broadcast();
}

void AGuliarPlayerState::SetAssignedRoomIndex(int32 InAssignedRoomIndex)
{
	AssignedRoomIndex = InAssignedRoomIndex;
	OnRep_AssignedRoomIndex();
}

void AGuliarPlayerState::SetHasSubmittedBuild(bool bInHasSubmittedBuild)
{
	bHasSubmittedBuild = bInHasSubmittedBuild;
	OnRep_HasSubmittedBuild();
}

void AGuliarPlayerState::SetHasLockedVote(bool bInHasLockedVote)
{
	bHasLockedVote = bInHasLockedVote;
	OnRep_HasLockedVote();
}

void AGuliarPlayerState::OnRep_AssignedRoomIndex()
{
	OnLobbyStateChanged.Broadcast();
}

void AGuliarPlayerState::OnRep_HasSubmittedBuild()
{
	OnLobbyStateChanged.Broadcast();
}

void AGuliarPlayerState::OnRep_HasLockedVote()
{
	OnLobbyStateChanged.Broadcast();
}
