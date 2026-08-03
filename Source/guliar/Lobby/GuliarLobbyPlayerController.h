#pragma once

#include "BuildSystem/GuliarBuildTypes.h"
#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "GuliarLobbyPlayerController.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FGuliarLobbyMessageReceived, const FText&, Message);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGuliarPersonalWordReceived, const FString&, PersonalWord, FName, PairId, const FString&, Category);

UCLASS()
class GULIAR_API AGuliarLobbyPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AGuliarLobbyPlayerController();

	UPROPERTY(BlueprintAssignable)
	FGuliarLobbyMessageReceived OnLobbyMessageReceived;

	UPROPERTY(BlueprintAssignable)
	FGuliarPersonalWordReceived OnPersonalWordReceived;

	UFUNCTION(BlueprintCallable, Category="Lobby")
	void RequestSetReady(bool bInReady);

	UFUNCTION(BlueprintCallable, Category="Lobby")
	void RequestSetDisplayName(const FString& InDisplayName);

	UFUNCTION(BlueprintCallable, Category="Lobby")
	void RequestStartLobbyGame();

	UFUNCTION(BlueprintPure, Category="Lobby")
	bool IsLocalLobbyHost() const;

	UFUNCTION(BlueprintPure, Category="Round")
	const FString& GetPersonalWord() const { return PersonalWord; }

	UFUNCTION(BlueprintPure, Category="Round")
	const FName& GetPersonalWordPairId() const { return PersonalWordPairId; }

	UFUNCTION(BlueprintPure, Category="Round")
	const FString& GetPersonalWordCategory() const { return PersonalWordCategory; }

	UFUNCTION(BlueprintCallable, Category="Build")
	void RequestSpawnDebugPiece(const FGuliarPieceSpawnRequest& SpawnRequest);

	UFUNCTION(Client, Reliable)
	void ClientReceiveLobbyMessage(const FText& Message);

	UFUNCTION(Client, Reliable)
	void ClientReceivePersonalWord(const FString& InPersonalWord, FName InPairId, const FString& InCategory);

protected:
	UFUNCTION(Server, Reliable)
	void ServerSetReady(bool bInReady);

	UFUNCTION(Server, Reliable)
	void ServerSetDisplayName(const FString& InDisplayName);

	UFUNCTION(Server, Reliable)
	void ServerRequestStartLobbyGame();

	UFUNCTION(Server, Reliable)
	void ServerSpawnDebugPiece(const FGuliarPieceSpawnRequest& SpawnRequest);

private:
	UPROPERTY(BlueprintReadOnly, Category="Round", meta=(AllowPrivateAccess="true"))
	FString PersonalWord;

	UPROPERTY(BlueprintReadOnly, Category="Round", meta=(AllowPrivateAccess="true"))
	FName PersonalWordPairId;

	UPROPERTY(BlueprintReadOnly, Category="Round", meta=(AllowPrivateAccess="true"))
	FString PersonalWordCategory;
};
