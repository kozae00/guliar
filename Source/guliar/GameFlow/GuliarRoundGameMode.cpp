#include "GameFlow/GuliarRoundGameMode.h"

#include "BuildSystem/GuliarBuildTypes.h"
#include "BuildSystem/GuliarPosePiece.h"
#include "BuildSystem/GuliarRoomBounds.h"
#include "Core/GuliarDeveloperSettings.h"
#include "Engine/DataTable.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFlow/GuliarRoundGameState.h"
#include "Lobby/GuliarLobbyPlayerController.h"
#include "Lobby/GuliarPlayerState.h"
#include "TimerManager.h"
#include "UI/GuliarDebugHUD.h"

AGuliarRoundGameMode::AGuliarRoundGameMode()
{
	PlayerControllerClass = AGuliarLobbyPlayerController::StaticClass();
	PlayerStateClass = AGuliarPlayerState::StaticClass();
	GameStateClass = AGuliarRoundGameState::StaticClass();
	HUDClass = AGuliarDebugHUD::StaticClass();
}

void AGuliarRoundGameMode::BeginPlay()
{
	Super::BeginPlay();
	CacheRoomBounds();
	StartRound();
}

void AGuliarRoundGameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);

	if (AGuliarLobbyPlayerController* LobbyPlayerController = Cast<AGuliarLobbyPlayerController>(NewPlayer))
	{
		ReapplySecretWordForController(LobbyPlayerController);
	}
}

void AGuliarRoundGameMode::StartRound()
{
	AssignRoomIndices();
	ChooseActiveWordPair();
	ChooseLiarPlayer();
	AssignSecretWords();
	EnterPhase(EGuliarRoundPhase::RoleReveal, GetPhaseDuration(EGuliarRoundPhase::RoleReveal), NSLOCTEXT("GuliarRound", "RoleRevealStatus", "Server assigned personal words. Role reveal in progress."));
}

void AGuliarRoundGameMode::HandleSpawnDebugPieceRequest(AGuliarLobbyPlayerController* RequestingController, const FGuliarPieceSpawnRequest& SpawnRequest)
{
	if (!IsValid(RequestingController))
	{
		return;
	}

	AGuliarPlayerState* RequestingPlayerState = RequestingController->GetPlayerState<AGuliarPlayerState>();
	FText FailureReason;
	if (!CanAcceptPieceSpawnRequest(RequestingPlayerState, SpawnRequest, FailureReason))
	{
		RequestingController->ClientReceiveLobbyMessage(FailureReason);
		return;
	}

	AGuliarRoomBounds* RoomBounds = FindRoomBoundsForPlayer(RequestingPlayerState);
	if (!IsValid(RoomBounds))
	{
		RequestingController->ClientReceiveLobbyMessage(NSLOCTEXT("GuliarBuild", "MissingRoomBounds", "No room bounds actor is configured for this player yet."));
		return;
	}

	FTransform SanitizedTransform = SpawnRequest.SpawnTransform;
	SanitizedTransform.SetLocation(RoomBounds->ClampLocationToRoom(SanitizedTransform.GetLocation()));

	const UGuliarDeveloperSettings* Settings = GetDeveloperSettings();
	const FVector Scale = SanitizedTransform.GetScale3D();
	const float SafeScaleValue = FMath::Clamp(Scale.GetMax(), Settings->MinPieceScale, Settings->MaxPieceScale);
	SanitizedTransform.SetScale3D(FVector(SafeScaleValue));

	FActorSpawnParameters SpawnParameters;
	SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	AGuliarPosePiece* PosePiece = GetWorld()->SpawnActor<AGuliarPosePiece>(AGuliarPosePiece::StaticClass(), SanitizedTransform, SpawnParameters);
	if (!IsValid(PosePiece))
	{
		RequestingController->ClientReceiveLobbyMessage(NSLOCTEXT("GuliarBuild", "SpawnFailed", "Server failed to create the piece."));
		return;
	}

	const FString OwnerPlayerId = RequestingPlayerState->GetUniqueId().IsValid()
		? RequestingPlayerState->GetUniqueId()->ToString()
		: FString::FromInt(RequestingPlayerState->GetPlayerId());

	PosePiece->InitializePiece(
		OwnerPlayerId,
		RequestingPlayerState->GetAssignedRoomIndex(),
		SpawnRequest.PoseId,
		SpawnRequest.ColorId,
		false);
}

void AGuliarRoundGameMode::AssignRoomIndices()
{
	TArray<AGuliarPlayerState*> Players = GetActivePlayerStates();
	for (int32 Index = 0; Index < Players.Num(); ++Index)
	{
		if (IsValid(Players[Index]))
		{
			Players[Index]->SetAssignedRoomIndex(Index);
			Players[Index]->SetHasSubmittedBuild(false);
			Players[Index]->SetHasLockedVote(false);
		}
	}
}

void AGuliarRoundGameMode::CacheRoomBounds()
{
	CachedRoomBounds.Reset();

	for (TActorIterator<AGuliarRoomBounds> It(GetWorld()); It; ++It)
	{
		CachedRoomBounds.Add(*It);
	}

	CachedRoomBounds.Sort([](const AGuliarRoomBounds& A, const AGuliarRoomBounds& B)
	{
		return A.GetRoomIndex() < B.GetRoomIndex();
	});
}

void AGuliarRoundGameMode::AdvanceFromRoleReveal()
{
	EnterPhase(EGuliarRoundPhase::Build, GetPhaseDuration(EGuliarRoundPhase::Build), NSLOCTEXT("GuliarRound", "BuildStatus", "Build phase has started."));
}

void AGuliarRoundGameMode::AdvanceFromBuild()
{
	EnterPhase(EGuliarRoundPhase::Showcase, GetPhaseDuration(EGuliarRoundPhase::Showcase), NSLOCTEXT("GuliarRound", "ShowcaseStatus", "Showcase phase has started."));
}

void AGuliarRoundGameMode::AdvanceFromShowcase()
{
	EnterPhase(EGuliarRoundPhase::Discussion, GetPhaseDuration(EGuliarRoundPhase::Discussion), NSLOCTEXT("GuliarRound", "DiscussionStatus", "Discussion phase has started."));
}

void AGuliarRoundGameMode::AdvanceFromDiscussion()
{
	EnterPhase(EGuliarRoundPhase::Vote, GetPhaseDuration(EGuliarRoundPhase::Vote), NSLOCTEXT("GuliarRound", "VoteStatus", "Vote phase has started."));
}

void AGuliarRoundGameMode::AdvanceFromVote()
{
	EnterPhase(EGuliarRoundPhase::Result, GetPhaseDuration(EGuliarRoundPhase::Result), NSLOCTEXT("GuliarRound", "ResultStatus", "Result phase has started."));
}

void AGuliarRoundGameMode::AdvanceFromResult()
{
	StartRound();
}

void AGuliarRoundGameMode::EnterPhase(EGuliarRoundPhase NewPhase, float DurationSeconds, const FText& StatusText)
{
	if (DurationSeconds > 0.0f)
	{
		GetWorldTimerManager().SetTimer(PhaseTimerHandle, this, &AGuliarRoundGameMode::HandlePhaseTimerElapsed, DurationSeconds, false);
	}
	else
	{
		GetWorldTimerManager().ClearTimer(PhaseTimerHandle);
	}

	if (AGuliarRoundGameState* RoundGameState = GetRoundGameState())
	{
		const float PhaseEndTime = GetWorld()->GetGameState() ? GetWorld()->GetGameState()->GetServerWorldTimeSeconds() + DurationSeconds : DurationSeconds;
		RoundGameState->ApplyRoundState(NewPhase, PhaseEndTime, StatusText, CurrentWordPair.PairId, CurrentWordPair.Category);
	}
}

void AGuliarRoundGameMode::RefreshRoundState(const FText& StatusText)
{
	if (AGuliarRoundGameState* RoundGameState = GetRoundGameState())
	{
		RoundGameState->ApplyRoundState(
			RoundGameState->GetCurrentPhase(),
			RoundGameState->GetPhaseEndServerTime(),
			StatusText,
			CurrentWordPair.PairId,
			CurrentWordPair.Category);
	}
}

void AGuliarRoundGameMode::AssignSecretWords()
{
	for (AGuliarPlayerState* PlayerState : GetActivePlayerStates())
	{
		if (!IsValid(PlayerState))
		{
			continue;
		}

		if (AGuliarLobbyPlayerController* PlayerController = Cast<AGuliarLobbyPlayerController>(PlayerState->GetOwner()))
		{
			PlayerController->ClientReceivePersonalWord(
				ResolvePersonalWordForPlayer(PlayerState),
				CurrentWordPair.PairId,
				CurrentWordPair.Category);
		}
	}
}

void AGuliarRoundGameMode::ReapplySecretWordForController(AGuliarLobbyPlayerController* PlayerController) const
{
	if (!IsValid(PlayerController))
	{
		return;
	}

	const AGuliarPlayerState* PlayerState = PlayerController->GetPlayerState<AGuliarPlayerState>();
	if (!IsValid(PlayerState) || CurrentWordPair.PairId.IsNone())
	{
		return;
	}

	PlayerController->ClientReceivePersonalWord(
		ResolvePersonalWordForPlayer(PlayerState),
		CurrentWordPair.PairId,
		CurrentWordPair.Category);
}

void AGuliarRoundGameMode::ChooseActiveWordPair()
{
	const UGuliarDeveloperSettings* Settings = GetDeveloperSettings();
	CachedWordPairsTable = Settings ? Cast<UDataTable>(Settings->WordPairsTable.TryLoad()) : nullptr;

	TArray<FName> CandidateRows;
	if (CachedWordPairsTable)
	{
		CandidateRows = CachedWordPairsTable->GetRowNames();
	}

	TArray<FName> EnabledRows;
	for (const FName& RowName : CandidateRows)
	{
		const FGuliarWordPairRow* Row = CachedWordPairsTable->FindRow<FGuliarWordPairRow>(RowName, TEXT("ChooseActiveWordPair"));
		if (Row && Row->bEnabled)
		{
			EnabledRows.Add(RowName);
		}
	}

	TArray<FName> EligibleRows;
	for (const FName& RowName : EnabledRows)
	{
		if (!RecentWordPairHistory.Contains(RowName))
		{
			EligibleRows.Add(RowName);
		}
	}

	const TArray<FName>& SelectionPool = EligibleRows.Num() > 0 ? EligibleRows : EnabledRows;

	if (EnabledRows.Num() == 0)
	{
		CurrentWordPairRowName = TEXT("placeholder_pair");
		CurrentWordPair.PairId = CurrentWordPairRowName;
		CurrentWordPair.Category = TEXT("Placeholder");
		CurrentWordPair.NormalWord = TEXT("식탁");
		CurrentWordPair.LiarWord = TEXT("카페");
		CurrentWordPair.Difficulty = TEXT("Easy");
		CurrentWordPair.MinPlayers = 4;
		CurrentWordPair.bEnabled = true;
		return;
	}

	CurrentWordPairRowName = SelectionPool[FMath::RandRange(0, SelectionPool.Num() - 1)];
	if (const FGuliarWordPairRow* SelectedRow = CachedWordPairsTable->FindRow<FGuliarWordPairRow>(CurrentWordPairRowName, TEXT("ChooseActiveWordPair")))
	{
		CurrentWordPair = *SelectedRow;
		if (CurrentWordPair.PairId.IsNone())
		{
			CurrentWordPair.PairId = CurrentWordPairRowName;
		}
	}

	RememberCurrentWordPair();
}

void AGuliarRoundGameMode::ChooseLiarPlayer()
{
	TArray<AGuliarPlayerState*> Players = GetActivePlayerStates();
	if (Players.Num() == 0)
	{
		CurrentLiarPlayerState = nullptr;
		return;
	}

	CurrentLiarPlayerState = Players[FMath::RandRange(0, Players.Num() - 1)];
}

void AGuliarRoundGameMode::HandlePhaseTimerElapsed()
{
	const AGuliarRoundGameState* RoundGameState = GetRoundGameState();
	if (!IsValid(RoundGameState))
	{
		return;
	}

	switch (RoundGameState->GetCurrentPhase())
	{
	case EGuliarRoundPhase::RoleReveal:
		AdvanceFromRoleReveal();
		break;
	case EGuliarRoundPhase::Build:
		AdvanceFromBuild();
		break;
	case EGuliarRoundPhase::Showcase:
		AdvanceFromShowcase();
		break;
	case EGuliarRoundPhase::Discussion:
		AdvanceFromDiscussion();
		break;
	case EGuliarRoundPhase::Vote:
		AdvanceFromVote();
		break;
	case EGuliarRoundPhase::Result:
		AdvanceFromResult();
		break;
	default:
		break;
	}
}

const UGuliarDeveloperSettings* AGuliarRoundGameMode::GetDeveloperSettings() const
{
	return GetDefault<UGuliarDeveloperSettings>();
}

AGuliarRoundGameState* AGuliarRoundGameMode::GetRoundGameState() const
{
	return GetGameState<AGuliarRoundGameState>();
}

TArray<AGuliarPlayerState*> AGuliarRoundGameMode::GetActivePlayerStates() const
{
	TArray<AGuliarPlayerState*> Result;

	if (!GameState)
	{
		return Result;
	}

	for (APlayerState* PlayerState : GameState->PlayerArray)
	{
		if (AGuliarPlayerState* GuliarPlayerState = Cast<AGuliarPlayerState>(PlayerState))
		{
			Result.Add(GuliarPlayerState);
		}
	}

	return Result;
}

float AGuliarRoundGameMode::GetPhaseDuration(EGuliarRoundPhase Phase) const
{
	const UGuliarDeveloperSettings* Settings = GetDeveloperSettings();
	if (!IsValid(Settings))
	{
		return 0.0f;
	}

	switch (Phase)
	{
	case EGuliarRoundPhase::RoleReveal:
		return Settings->RoleRevealDurationSeconds;
	case EGuliarRoundPhase::Build:
		return Settings->BuildDurationSeconds;
	case EGuliarRoundPhase::Showcase:
		return Settings->ShowcaseDurationSeconds;
	case EGuliarRoundPhase::Discussion:
		return Settings->DiscussionDurationSeconds;
	case EGuliarRoundPhase::Vote:
		return Settings->VoteDurationSeconds;
	case EGuliarRoundPhase::Result:
		return Settings->ResultDurationSeconds;
	default:
		return 0.0f;
	}
}

const FGuliarWordPairRow* AGuliarRoundGameMode::GetCurrentWordPair() const
{
	return CurrentWordPair.PairId.IsNone() ? nullptr : &CurrentWordPair;
}

FString AGuliarRoundGameMode::ResolvePersonalWordForPlayer(const AGuliarPlayerState* PlayerState) const
{
	if (!IsValid(PlayerState))
	{
		return FString();
	}

	const FGuliarWordPairRow* WordPair = GetCurrentWordPair();
	if (!WordPair)
	{
		return FString();
	}

	return CurrentLiarPlayerState.Get() == PlayerState ? WordPair->LiarWord : WordPair->NormalWord;
}

void AGuliarRoundGameMode::RememberCurrentWordPair()
{
	if (CurrentWordPairRowName.IsNone())
	{
		return;
	}

	RecentWordPairHistory.Add(CurrentWordPairRowName);

	constexpr int32 MaxRecentWordPairs = 5;
	while (RecentWordPairHistory.Num() > MaxRecentWordPairs)
	{
		RecentWordPairHistory.RemoveAt(0);
	}
}

bool AGuliarRoundGameMode::CanAcceptPieceSpawnRequest(const AGuliarPlayerState* RequestingPlayerState, const FGuliarPieceSpawnRequest& SpawnRequest, FText& OutFailureReason) const
{
	const AGuliarRoundGameState* RoundGameState = GetRoundGameState();
	if (!IsValid(RequestingPlayerState) || !IsValid(RoundGameState))
	{
		OutFailureReason = NSLOCTEXT("GuliarBuild", "InvalidState", "Round state is not ready yet.");
		return false;
	}

	if (RoundGameState->GetCurrentPhase() != EGuliarRoundPhase::Build)
	{
		OutFailureReason = NSLOCTEXT("GuliarBuild", "BuildOnly", "Pieces can only be created during the Build phase.");
		return false;
	}

	if (RequestingPlayerState->HasSubmittedBuild())
	{
		OutFailureReason = NSLOCTEXT("GuliarBuild", "AlreadySubmitted", "This player already submitted the build.");
		return false;
	}

	const UGuliarDeveloperSettings* Settings = GetDeveloperSettings();
	if (!IsValid(Settings))
	{
		OutFailureReason = NSLOCTEXT("GuliarBuild", "MissingSettings", "Developer settings are unavailable.");
		return false;
	}

	if (GetCurrentPieceCountForPlayer(RequestingPlayerState) >= Settings->MaxPiecesPerPlayer)
	{
		OutFailureReason = NSLOCTEXT("GuliarBuild", "PieceLimit", "This player already reached the piece limit.");
		return false;
	}

	if (!FindRoomBoundsForPlayer(RequestingPlayerState))
	{
		OutFailureReason = NSLOCTEXT("GuliarBuild", "RoomNotFound", "Room bounds for this player are missing.");
		return false;
	}

	const FVector Location = SpawnRequest.SpawnTransform.GetLocation();
	const FVector Scale = SpawnRequest.SpawnTransform.GetScale3D();
	const bool bHasFiniteLocation = FMath::IsFinite(Location.X) && FMath::IsFinite(Location.Y) && FMath::IsFinite(Location.Z);
	const bool bHasFiniteScale = FMath::IsFinite(Scale.X) && FMath::IsFinite(Scale.Y) && FMath::IsFinite(Scale.Z);
	if (!bHasFiniteLocation || !bHasFiniteScale)
	{
		OutFailureReason = NSLOCTEXT("GuliarBuild", "NonFiniteTransform", "Transform contains invalid numeric values.");
		return false;
	}

	const float RequestedMaxScale = Scale.GetMax();
	if (RequestedMaxScale < Settings->MinPieceScale || RequestedMaxScale > Settings->MaxPieceScale)
	{
		OutFailureReason = NSLOCTEXT("GuliarBuild", "ScaleOutOfRange", "Requested piece scale is outside the allowed range.");
		return false;
	}

	return true;
}

AGuliarRoomBounds* AGuliarRoundGameMode::FindRoomBoundsForPlayer(const AGuliarPlayerState* PlayerState) const
{
	if (!IsValid(PlayerState))
	{
		return nullptr;
	}

	for (AGuliarRoomBounds* RoomBounds : CachedRoomBounds)
	{
		if (IsValid(RoomBounds) && RoomBounds->GetRoomIndex() == PlayerState->GetAssignedRoomIndex())
		{
			return RoomBounds;
		}
	}

	return nullptr;
}

int32 AGuliarRoundGameMode::GetCurrentPieceCountForPlayer(const AGuliarPlayerState* PlayerState) const
{
	if (!IsValid(PlayerState) || !GetWorld())
	{
		return 0;
	}

	const FString OwnerPlayerId = PlayerState->GetUniqueId().IsValid()
		? PlayerState->GetUniqueId()->ToString()
		: FString::FromInt(PlayerState->GetPlayerId());

	int32 PieceCount = 0;
	for (TActorIterator<AGuliarPosePiece> It(GetWorld()); It; ++It)
	{
		if (It->GetOwnerPlayerId() == OwnerPlayerId)
		{
			++PieceCount;
		}
	}

	return PieceCount;
}
