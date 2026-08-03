#pragma once

#include "CoreMinimal.h"
#include "GameFlow/GuliarGameModeBase.h"
#include "GameFlow/GuliarRoundTypes.h"
#include "GuliarRoundGameMode.generated.h"

class AGuliarLobbyPlayerController;
class AGuliarPlayerState;
class AGuliarRoundGameState;
class AGuliarRoomBounds;
class UDataTable;
class UGuliarDeveloperSettings;
struct FGuliarPieceSpawnRequest;

UCLASS()
class GULIAR_API AGuliarRoundGameMode : public AGuliarGameModeBase
{
	GENERATED_BODY()

public:
	AGuliarRoundGameMode();

	virtual void BeginPlay() override;
	virtual void PostLogin(APlayerController* NewPlayer) override;
	void HandleSpawnDebugPieceRequest(AGuliarLobbyPlayerController* RequestingController, const FGuliarPieceSpawnRequest& SpawnRequest);

protected:
	void StartRound();
	void AssignRoomIndices();
	void CacheRoomBounds();
	void AdvanceFromRoleReveal();
	void AdvanceFromBuild();
	void AdvanceFromShowcase();
	void AdvanceFromDiscussion();
	void AdvanceFromVote();
	void AdvanceFromResult();
	void EnterPhase(EGuliarRoundPhase NewPhase, float DurationSeconds, const FText& StatusText);
	void RefreshRoundState(const FText& StatusText);
	void AssignSecretWords();
	void ReapplySecretWordForController(AGuliarLobbyPlayerController* PlayerController) const;
	void ChooseActiveWordPair();
	void ChooseLiarPlayer();
	void RememberCurrentWordPair();
	bool CanAcceptPieceSpawnRequest(const AGuliarPlayerState* RequestingPlayerState, const FGuliarPieceSpawnRequest& SpawnRequest, FText& OutFailureReason) const;
	AGuliarRoomBounds* FindRoomBoundsForPlayer(const AGuliarPlayerState* PlayerState) const;
	int32 GetCurrentPieceCountForPlayer(const AGuliarPlayerState* PlayerState) const;

	UFUNCTION()
	void HandlePhaseTimerElapsed();

private:
	const UGuliarDeveloperSettings* GetDeveloperSettings() const;
	AGuliarRoundGameState* GetRoundGameState() const;
	TArray<AGuliarPlayerState*> GetActivePlayerStates() const;
	float GetPhaseDuration(EGuliarRoundPhase Phase) const;
	const FGuliarWordPairRow* GetCurrentWordPair() const;
	FString ResolvePersonalWordForPlayer(const AGuliarPlayerState* PlayerState) const;

	UPROPERTY()
	TObjectPtr<UDataTable> CachedWordPairsTable;

	UPROPERTY()
	TArray<FName> RecentWordPairHistory;

	UPROPERTY()
	TArray<TObjectPtr<AGuliarRoomBounds>> CachedRoomBounds;

	FName CurrentWordPairRowName;
	FGuliarWordPairRow CurrentWordPair;
	TWeakObjectPtr<AGuliarPlayerState> CurrentLiarPlayerState;
	FTimerHandle PhaseTimerHandle;
};
