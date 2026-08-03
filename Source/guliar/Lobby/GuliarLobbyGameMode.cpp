#include "Lobby/GuliarLobbyGameMode.h"

#include "BuildSystem/GuliarPrototypeLobbyStage.h"
#include "Core/GuliarDeveloperSettings.h"
#include "EngineUtils.h"
#include "GameFramework/GameStateBase.h"
#include "Lobby/GuliarLobbyGameState.h"
#include "Lobby/GuliarLobbyPlayerController.h"
#include "Lobby/GuliarPlayerState.h"
#include "UI/GuliarDebugHUD.h"

AGuliarLobbyGameMode::AGuliarLobbyGameMode()
{
	PlayerControllerClass = AGuliarLobbyPlayerController::StaticClass();
	PlayerStateClass = AGuliarPlayerState::StaticClass();
	GameStateClass = AGuliarLobbyGameState::StaticClass();
	HUDClass = AGuliarDebugHUD::StaticClass();
	bUseSeamlessTravel = true;
}

void AGuliarLobbyGameMode::BeginPlay()
{
	Super::BeginPlay();
	EnsurePrototypeLobbyStage();
}

void AGuliarLobbyGameMode::HandleReadyRequest(AGuliarLobbyPlayerController* RequestingController, bool bInReady)
{
	if (!IsValid(RequestingController))
	{
		return;
	}

	if (AGuliarPlayerState* GuliarPlayerState = RequestingController->GetPlayerState<AGuliarPlayerState>())
	{
		GuliarPlayerState->SetLobbyReady(bInReady);
		RefreshLobbyState();
	}
}

void AGuliarLobbyGameMode::HandleDisplayNameRequest(AGuliarLobbyPlayerController* RequestingController, const FString& InDisplayName)
{
	if (!IsValid(RequestingController))
	{
		return;
	}

	if (AGuliarPlayerState* GuliarPlayerState = RequestingController->GetPlayerState<AGuliarPlayerState>())
	{
		GuliarPlayerState->SetLobbyDisplayName(InDisplayName);
		RefreshLobbyState();
	}
}

void AGuliarLobbyGameMode::HandleStartMatchRequest(AGuliarLobbyPlayerController* RequestingController)
{
	if (!IsValid(RequestingController))
	{
		return;
	}

	const AGuliarPlayerState* RequestingPlayerState = RequestingController->GetPlayerState<AGuliarPlayerState>();
	if (!IsValid(RequestingPlayerState) || !RequestingPlayerState->IsLobbyHost())
	{
		SendLobbyMessage(RequestingController, NSLOCTEXT("GuliarLobby", "HostOnlyStart", "Only the host can start the session."));
		return;
	}

	if (!CanStartLobbyMatch())
	{
		SendLobbyMessage(RequestingController, BuildLobbyStatusText());
		return;
	}

	TravelToGameMap();
}

void AGuliarLobbyGameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);

	if (AGuliarPlayerState* GuliarPlayerState = NewPlayer->GetPlayerState<AGuliarPlayerState>())
	{
		GuliarPlayerState->SetLobbyDisplayName(BuildDefaultDisplayName(GuliarPlayerState));
		GuliarPlayerState->SetLobbyReady(false);
		GuliarPlayerState->SetLobbyHost(false);
	}

	AssignHostIfNeeded();
	RefreshLobbyState();
}

void AGuliarLobbyGameMode::Logout(AController* Exiting)
{
	Super::Logout(Exiting);
	AssignHostIfNeeded();
	RefreshLobbyState();
}

bool AGuliarLobbyGameMode::CanStartLobbyMatch() const
{
	const UGuliarDeveloperSettings* Settings = GetDeveloperSettings();
	const int32 MinimumPlayers = IsValid(Settings) ? FMath::Max(2, Settings->RecommendedMinPlayers) : 4;
	const bool bAllowOverride = IsDevelopmentStartOverrideEnabled();

	int32 ConnectedPlayers = 0;
	for (APlayerState* PlayerState : GameState->PlayerArray)
	{
		const AGuliarPlayerState* GuliarPlayerState = Cast<AGuliarPlayerState>(PlayerState);
		if (!IsValid(GuliarPlayerState))
		{
			continue;
		}

		++ConnectedPlayers;
		if (!GuliarPlayerState->IsLobbyReady())
		{
			return false;
		}
	}

	return ConnectedPlayers >= MinimumPlayers || (bAllowOverride && ConnectedPlayers >= 2);
}

bool AGuliarLobbyGameMode::IsDevelopmentStartOverrideEnabled() const
{
	const UGuliarDeveloperSettings* Settings = GetDeveloperSettings();
	return IsValid(Settings) && Settings->bAllowDevelopmentStartWithFewerPlayers;
}

void AGuliarLobbyGameMode::RefreshLobbyState()
{
	if (AGuliarLobbyGameState* LobbyGameState = GetGuliarLobbyGameState())
	{
		LobbyGameState->ApplyLobbySnapshot(
			BuildLobbyPlayerList(),
			FindCurrentHostPlayerId(),
			CanStartLobbyMatch(),
			BuildLobbyStatusText());
	}
}

void AGuliarLobbyGameMode::AssignHostIfNeeded()
{
	AGuliarPlayerState* CurrentHost = nullptr;
	AGuliarPlayerState* FirstEligiblePlayer = nullptr;

	for (APlayerState* PlayerState : GameState->PlayerArray)
	{
		AGuliarPlayerState* GuliarPlayerState = Cast<AGuliarPlayerState>(PlayerState);
		if (!IsValid(GuliarPlayerState))
		{
			continue;
		}

		if (!IsValid(FirstEligiblePlayer))
		{
			FirstEligiblePlayer = GuliarPlayerState;
		}

		if (GuliarPlayerState->IsLobbyHost())
		{
			CurrentHost = GuliarPlayerState;
		}
	}

	if (!IsValid(CurrentHost) && IsValid(FirstEligiblePlayer))
	{
		FirstEligiblePlayer->SetLobbyHost(true);
		CurrentHost = FirstEligiblePlayer;
	}

	for (APlayerState* PlayerState : GameState->PlayerArray)
	{
		AGuliarPlayerState* GuliarPlayerState = Cast<AGuliarPlayerState>(PlayerState);
		if (IsValid(GuliarPlayerState) && GuliarPlayerState != CurrentHost)
		{
			GuliarPlayerState->SetLobbyHost(false);
		}
	}
}

void AGuliarLobbyGameMode::EnsurePrototypeLobbyStage()
{
	if (!GetWorld())
	{
		return;
	}

	for (TActorIterator<AGuliarPrototypeLobbyStage> It(GetWorld()); It; ++It)
	{
		return;
	}

	FActorSpawnParameters SpawnParameters;
	SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	GetWorld()->SpawnActor<AGuliarPrototypeLobbyStage>(
		AGuliarPrototypeLobbyStage::StaticClass(),
		FVector::ZeroVector,
		FRotator::ZeroRotator,
		SpawnParameters);
}

FString AGuliarLobbyGameMode::BuildDefaultDisplayName(const AGuliarPlayerState* GuliarPlayerState) const
{
	if (IsValid(GuliarPlayerState) && GuliarPlayerState->GetPlayerId() > 0)
	{
		return FString::Printf(TEXT("Player %d"), GuliarPlayerState->GetPlayerId());
	}

	return TEXT("Player");
}

FText AGuliarLobbyGameMode::BuildLobbyStatusText() const
{
	const UGuliarDeveloperSettings* Settings = GetDeveloperSettings();
	const int32 MinimumPlayers = IsValid(Settings) ? FMath::Max(2, Settings->RecommendedMinPlayers) : 4;
	const bool bAllowOverride = IsDevelopmentStartOverrideEnabled();

	int32 ConnectedPlayers = 0;
	int32 ReadyPlayers = 0;

	for (APlayerState* PlayerState : GameState->PlayerArray)
	{
		const AGuliarPlayerState* GuliarPlayerState = Cast<AGuliarPlayerState>(PlayerState);
		if (!IsValid(GuliarPlayerState))
		{
			continue;
		}

		++ConnectedPlayers;
		if (GuliarPlayerState->IsLobbyReady())
		{
			++ReadyPlayers;
		}
	}

	if (ConnectedPlayers < MinimumPlayers && !(bAllowOverride && ConnectedPlayers >= 2))
	{
		return FText::Format(
			NSLOCTEXT("GuliarLobby", "WaitingForPlayers", "Waiting for more players ({0}/{1})."),
			FText::AsNumber(ConnectedPlayers),
			FText::AsNumber(MinimumPlayers));
	}

	if (ReadyPlayers < ConnectedPlayers)
	{
		return FText::Format(
			NSLOCTEXT("GuliarLobby", "WaitingForReady", "Waiting for everyone to ready up ({0}/{1})."),
			FText::AsNumber(ReadyPlayers),
			FText::AsNumber(ConnectedPlayers));
	}

	return NSLOCTEXT("GuliarLobby", "ReadyToStart", "All players are ready. Host can start.");
}

TArray<FGuliarLobbyPlayerInfo> AGuliarLobbyGameMode::BuildLobbyPlayerList() const
{
	TArray<FGuliarLobbyPlayerInfo> Result;
	Result.Reserve(GameState->PlayerArray.Num());

	for (APlayerState* PlayerState : GameState->PlayerArray)
	{
		const AGuliarPlayerState* GuliarPlayerState = Cast<AGuliarPlayerState>(PlayerState);
		if (!IsValid(GuliarPlayerState))
		{
			continue;
		}

		FGuliarLobbyPlayerInfo PlayerInfo;
		PlayerInfo.PlayerId = GuliarPlayerState->GetUniqueId().IsValid()
			? GuliarPlayerState->GetUniqueId()->ToString()
			: FString::FromInt(GuliarPlayerState->GetPlayerId());
		PlayerInfo.DisplayName = GuliarPlayerState->GetLobbyDisplayName();
		PlayerInfo.bIsHost = GuliarPlayerState->IsLobbyHost();
		PlayerInfo.bIsReady = GuliarPlayerState->IsLobbyReady();
		Result.Add(PlayerInfo);
	}

	return Result;
}

FString AGuliarLobbyGameMode::FindCurrentHostPlayerId() const
{
	for (APlayerState* PlayerState : GameState->PlayerArray)
	{
		const AGuliarPlayerState* GuliarPlayerState = Cast<AGuliarPlayerState>(PlayerState);
		if (!IsValid(GuliarPlayerState) || !GuliarPlayerState->IsLobbyHost())
		{
			continue;
		}

		return GuliarPlayerState->GetUniqueId().IsValid()
			? GuliarPlayerState->GetUniqueId()->ToString()
			: FString::FromInt(GuliarPlayerState->GetPlayerId());
	}

	return FString();
}

void AGuliarLobbyGameMode::SendLobbyMessage(AGuliarLobbyPlayerController* TargetController, const FText& Message) const
{
	if (IsValid(TargetController))
	{
		TargetController->ClientReceiveLobbyMessage(Message);
	}
}

void AGuliarLobbyGameMode::TravelToGameMap()
{
	const UGuliarDeveloperSettings* Settings = GetDeveloperSettings();
	if (!IsValid(Settings) || Settings->GameMapPath.IsNull())
	{
		if (AGuliarLobbyPlayerController* HostController = GetWorld()->GetFirstPlayerController<AGuliarLobbyPlayerController>())
		{
			SendLobbyMessage(HostController, NSLOCTEXT("GuliarLobby", "MissingGameMap", "Game map is not configured yet."));
		}
		return;
	}

	const FString MapPath = FString::Printf(TEXT("%s?game=/Script/guliar.GuliarRoundGameMode"), *Settings->GameMapPath.ToString());
	GetWorld()->ServerTravel(MapPath);
}

const UGuliarDeveloperSettings* AGuliarLobbyGameMode::GetDeveloperSettings() const
{
	return GetDefault<UGuliarDeveloperSettings>();
}

AGuliarLobbyGameState* AGuliarLobbyGameMode::GetGuliarLobbyGameState() const
{
	return GetGameState<AGuliarLobbyGameState>();
}
