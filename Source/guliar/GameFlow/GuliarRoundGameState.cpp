#include "GameFlow/GuliarRoundGameState.h"

#include "Net/UnrealNetwork.h"

AGuliarRoundGameState::AGuliarRoundGameState()
{
	bReplicates = true;
}

float AGuliarRoundGameState::GetRemainingPhaseTime() const
{
	if (!HasAuthority() && GetServerWorldTimeSeconds() <= 0.0)
	{
		return 0.0f;
	}

	return FMath::Max(0.0f, PhaseEndServerTime - GetServerWorldTimeSeconds());
}

void AGuliarRoundGameState::ApplyRoundState(EGuliarRoundPhase InPhase, float InPhaseEndServerTime, const FText& InRoundStatusText, FName InActivePairId, const FString& InActiveCategory)
{
	CurrentPhase = InPhase;
	PhaseEndServerTime = InPhaseEndServerTime;
	RoundStatusText = InRoundStatusText;
	ActivePairId = InActivePairId;
	ActiveCategory = InActiveCategory;
	BroadcastRoundStateUpdated();
}

void AGuliarRoundGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AGuliarRoundGameState, CurrentPhase);
	DOREPLIFETIME(AGuliarRoundGameState, PhaseEndServerTime);
	DOREPLIFETIME(AGuliarRoundGameState, RoundStatusText);
	DOREPLIFETIME(AGuliarRoundGameState, ActivePairId);
	DOREPLIFETIME(AGuliarRoundGameState, ActiveCategory);
}

void AGuliarRoundGameState::OnRep_CurrentPhase()
{
	BroadcastRoundStateUpdated();
}

void AGuliarRoundGameState::OnRep_PhaseEndServerTime()
{
	BroadcastRoundStateUpdated();
}

void AGuliarRoundGameState::OnRep_RoundStatusText()
{
	BroadcastRoundStateUpdated();
}

void AGuliarRoundGameState::OnRep_ActivePairId()
{
	BroadcastRoundStateUpdated();
}

void AGuliarRoundGameState::OnRep_ActiveCategory()
{
	BroadcastRoundStateUpdated();
}

void AGuliarRoundGameState::BroadcastRoundStateUpdated()
{
	OnRoundStateUpdated.Broadcast();
}
