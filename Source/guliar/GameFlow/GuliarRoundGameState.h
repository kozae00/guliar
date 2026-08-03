#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "GameFlow/GuliarRoundTypes.h"
#include "GuliarRoundGameState.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FGuliarRoundStateUpdated);

UCLASS()
class GULIAR_API AGuliarRoundGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	AGuliarRoundGameState();

	UPROPERTY(BlueprintAssignable)
	FGuliarRoundStateUpdated OnRoundStateUpdated;

	UFUNCTION(BlueprintPure, Category="Round")
	EGuliarRoundPhase GetCurrentPhase() const { return CurrentPhase; }

	UFUNCTION(BlueprintPure, Category="Round")
	float GetPhaseEndServerTime() const { return PhaseEndServerTime; }

	UFUNCTION(BlueprintPure, Category="Round")
	float GetRemainingPhaseTime() const;

	UFUNCTION(BlueprintPure, Category="Round")
	const FText& GetRoundStatusText() const { return RoundStatusText; }

	UFUNCTION(BlueprintPure, Category="Round")
	const FName& GetActivePairId() const { return ActivePairId; }

	UFUNCTION(BlueprintPure, Category="Round")
	const FString& GetActiveCategory() const { return ActiveCategory; }

	void ApplyRoundState(EGuliarRoundPhase InPhase, float InPhaseEndServerTime, const FText& InRoundStatusText, FName InActivePairId, const FString& InActiveCategory);

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

protected:
	UFUNCTION()
	void OnRep_CurrentPhase();

	UFUNCTION()
	void OnRep_PhaseEndServerTime();

	UFUNCTION()
	void OnRep_RoundStatusText();

	UFUNCTION()
	void OnRep_ActivePairId();

	UFUNCTION()
	void OnRep_ActiveCategory();

private:
	void BroadcastRoundStateUpdated();

	UPROPERTY(ReplicatedUsing=OnRep_CurrentPhase, BlueprintReadOnly, Category="Round", meta=(AllowPrivateAccess="true"))
	EGuliarRoundPhase CurrentPhase = EGuliarRoundPhase::Lobby;

	UPROPERTY(ReplicatedUsing=OnRep_PhaseEndServerTime, BlueprintReadOnly, Category="Round", meta=(AllowPrivateAccess="true"))
	float PhaseEndServerTime = 0.0f;

	UPROPERTY(ReplicatedUsing=OnRep_RoundStatusText, BlueprintReadOnly, Category="Round", meta=(AllowPrivateAccess="true"))
	FText RoundStatusText;

	UPROPERTY(ReplicatedUsing=OnRep_ActivePairId, BlueprintReadOnly, Category="Round", meta=(AllowPrivateAccess="true"))
	FName ActivePairId;

	UPROPERTY(ReplicatedUsing=OnRep_ActiveCategory, BlueprintReadOnly, Category="Round", meta=(AllowPrivateAccess="true"))
	FString ActiveCategory;
};
