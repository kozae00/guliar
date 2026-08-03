#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "GuliarPlayerState.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FGuliarPlayerStateChanged);

UCLASS()
class GULIAR_API AGuliarPlayerState : public APlayerState
{
	GENERATED_BODY()

public:
	AGuliarPlayerState();

	UPROPERTY(BlueprintAssignable)
	FGuliarPlayerStateChanged OnLobbyStateChanged;

	UFUNCTION(BlueprintPure, Category="Lobby")
	const FString& GetLobbyDisplayName() const { return LobbyDisplayName; }

	UFUNCTION(BlueprintPure, Category="Lobby")
	bool IsLobbyReady() const { return bLobbyReady; }

	UFUNCTION(BlueprintPure, Category="Lobby")
	bool IsLobbyHost() const { return bLobbyHost; }

	UFUNCTION(BlueprintPure, Category="Round")
	int32 GetAssignedRoomIndex() const { return AssignedRoomIndex; }

	UFUNCTION(BlueprintPure, Category="Round")
	bool HasSubmittedBuild() const { return bHasSubmittedBuild; }

	UFUNCTION(BlueprintPure, Category="Round")
	bool HasLockedVote() const { return bHasLockedVote; }

	void SetLobbyDisplayName(const FString& InDisplayName);
	void SetLobbyReady(bool bInReady);
	void SetLobbyHost(bool bInHost);
	void SetAssignedRoomIndex(int32 InAssignedRoomIndex);
	void SetHasSubmittedBuild(bool bInHasSubmittedBuild);
	void SetHasLockedVote(bool bInHasLockedVote);

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

protected:
	UFUNCTION()
	void OnRep_LobbyDisplayName();

	UFUNCTION()
	void OnRep_LobbyReady();

	UFUNCTION()
	void OnRep_LobbyHost();

	UFUNCTION()
	void OnRep_AssignedRoomIndex();

	UFUNCTION()
	void OnRep_HasSubmittedBuild();

	UFUNCTION()
	void OnRep_HasLockedVote();

private:
	UPROPERTY(ReplicatedUsing=OnRep_LobbyDisplayName, BlueprintReadOnly, Category="Lobby", meta=(AllowPrivateAccess="true"))
	FString LobbyDisplayName;

	UPROPERTY(ReplicatedUsing=OnRep_LobbyReady, BlueprintReadOnly, Category="Lobby", meta=(AllowPrivateAccess="true"))
	bool bLobbyReady = false;

	UPROPERTY(ReplicatedUsing=OnRep_LobbyHost, BlueprintReadOnly, Category="Lobby", meta=(AllowPrivateAccess="true"))
	bool bLobbyHost = false;

	UPROPERTY(ReplicatedUsing=OnRep_AssignedRoomIndex, BlueprintReadOnly, Category="Round", meta=(AllowPrivateAccess="true"))
	int32 AssignedRoomIndex = INDEX_NONE;

	UPROPERTY(ReplicatedUsing=OnRep_HasSubmittedBuild, BlueprintReadOnly, Category="Round", meta=(AllowPrivateAccess="true"))
	bool bHasSubmittedBuild = false;

	UPROPERTY(ReplicatedUsing=OnRep_HasLockedVote, BlueprintReadOnly, Category="Round", meta=(AllowPrivateAccess="true"))
	bool bHasLockedVote = false;
};
