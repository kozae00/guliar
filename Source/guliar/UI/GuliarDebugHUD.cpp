#include "UI/GuliarDebugHUD.h"

#include "CanvasItem.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "GameFlow/GuliarRoundGameState.h"
#include "GameFlow/GuliarRoundTypes.h"
#include "Lobby/GuliarLobbyGameState.h"
#include "Lobby/GuliarLobbyPlayerController.h"
#include "Lobby/GuliarPlayerState.h"

namespace
{
	const FLinearColor AppBg(0.04f, 0.05f, 0.07f, 0.82f);
	const FLinearColor PanelBg(0.08f, 0.10f, 0.14f, 0.92f);
	const FLinearColor AccentOrange(0.94f, 0.39f, 0.21f, 1.0f);
	const FLinearColor AccentBlue(0.27f, 0.66f, 1.0f, 1.0f);
	const FLinearColor AccentGreen(0.32f, 0.84f, 0.56f, 1.0f);
	const FLinearColor AccentYellow(0.96f, 0.80f, 0.28f, 1.0f);
	const FLinearColor TextPrimary(0.95f, 0.94f, 0.91f, 1.0f);
	const FLinearColor TextMuted(0.62f, 0.66f, 0.74f, 1.0f);
	const FLinearColor Divider(1.0f, 1.0f, 1.0f, 0.07f);
}

void AGuliarDebugHUD::DrawHUD()
{
	Super::DrawHUD();

	if (!Canvas || !GEngine)
	{
		return;
	}

	DrawBackdrop();

	const AGuliarLobbyGameState* LobbyGameState = GetWorld() ? GetWorld()->GetGameState<AGuliarLobbyGameState>() : nullptr;
	const AGuliarRoundGameState* RoundGameState = GetWorld() ? GetWorld()->GetGameState<AGuliarRoundGameState>() : nullptr;
	const AGuliarLobbyPlayerController* LobbyPlayerController = Cast<AGuliarLobbyPlayerController>(GetOwningPlayerController());
	const AGuliarPlayerState* PlayerState = LobbyPlayerController ? LobbyPlayerController->GetPlayerState<AGuliarPlayerState>() : nullptr;

	DrawHeaderBar(LobbyGameState, RoundGameState, LobbyPlayerController);

	float LeftY = 104.0f;
	DrawLobbyPanel(36.0f, LeftY, 430.0f, LobbyGameState, LobbyPlayerController);

	float RightY = 104.0f;
	DrawRoundPanel(Canvas->ClipX - 396.0f, RightY, 360.0f, RoundGameState, LobbyPlayerController, PlayerState);
}

void AGuliarDebugHUD::DrawBackdrop()
{
	DrawRect(AppBg, 18.0f, 18.0f, Canvas->ClipX - 36.0f, 72.0f);
}

void AGuliarDebugHUD::DrawHeaderBar(
	const AGuliarLobbyGameState* LobbyGameState,
	const AGuliarRoundGameState* RoundGameState,
	const AGuliarLobbyPlayerController* LobbyPlayerController)
{
	DrawTextLine(TEXT("MECHALIAR"), 40.0f, 28.0f, GEngine->GetLargeFont(), TextPrimary, 1.0f);
	DrawTextLine(TEXT("Prototype Multiplayer Lobby"), 42.0f, 62.0f, GEngine->GetMediumFont(), TextMuted, 0.9f);

	const FString PhaseLabel = RoundGameState ? BuildPhaseLabel() : TEXT("Lobby");
	DrawPill(Canvas->ClipX - 214.0f, 30.0f, 84.0f, 30.0f, AccentOrange, PhaseLabel);

	FString StatusLine = TEXT("Waiting");
	if (LobbyGameState)
	{
		StatusLine = LobbyGameState->GetLobbyStatusText().ToString();
	}
	else if (RoundGameState)
	{
		StatusLine = RoundGameState->GetRoundStatusText().ToString();
	}

	DrawTextLine(StatusLine, Canvas->ClipX - 314.0f, 66.0f, GEngine->GetMediumFont(), TextMuted, 0.85f);

	if (LobbyPlayerController)
	{
		const FString HostLabel = LobbyPlayerController->IsLocalLobbyHost() ? TEXT("HOST") : TEXT("PLAYER");
		DrawPill(Canvas->ClipX - 120.0f, 30.0f, 72.0f, 30.0f, LobbyPlayerController->IsLocalLobbyHost() ? AccentBlue : AccentGreen, HostLabel);
	}
}

void AGuliarDebugHUD::DrawLobbyPanel(
	float X,
	float& InOutY,
	float Width,
	const AGuliarLobbyGameState* LobbyGameState,
	const AGuliarLobbyPlayerController* LobbyPlayerController)
{
	if (!IsValid(LobbyGameState) || !IsValid(LobbyPlayerController))
	{
		return;
	}

	const float StartY = InOutY;
	const TArray<FGuliarLobbyPlayerInfo>& Players = LobbyGameState->GetLobbyPlayers();
	const float Height = 174.0f + Players.Num() * 34.0f;

	DrawPanel(X, StartY, Width, Height, PanelBg);
	DrawSectionTitle(TEXT("Lobby Roster"), X + 18.0f, StartY + 18.0f, AccentBlue);
	DrawDivider(X + 18.0f, StartY + 58.0f, Width - 36.0f);

	DrawLabelValue(TEXT("Players"), FString::Printf(TEXT("%d / %d"), LobbyGameState->GetConnectedPlayerCount(), FMath::Max(4, LobbyGameState->GetConnectedPlayerCount())), X + 18.0f, StartY + 76.0f, Width - 36.0f);
	DrawLabelValue(TEXT("Ready"), FString::Printf(TEXT("%d"), LobbyGameState->GetReadyPlayerCount()), X + 18.0f, StartY + 104.0f, Width - 36.0f);
	DrawLabelValue(TEXT("Start"), LobbyGameState->CanStartMatch() ? TEXT("Available") : TEXT("Locked"), X + 18.0f, StartY + 132.0f, Width - 36.0f);

	float RowY = StartY + 176.0f;
	for (int32 Index = 0; Index < Players.Num(); ++Index)
	{
		DrawPlayerRow(X + 18.0f, RowY, Width - 36.0f, Players[Index], Index);
		RowY += 34.0f;
	}

	InOutY = StartY + Height + 16.0f;
}

void AGuliarDebugHUD::DrawRoundPanel(
	float X,
	float& InOutY,
	float Width,
	const AGuliarRoundGameState* RoundGameState,
	const AGuliarLobbyPlayerController* LobbyPlayerController,
	const AGuliarPlayerState* PlayerState)
{
	if (!IsValid(RoundGameState) || !IsValid(LobbyPlayerController))
	{
		return;
	}

	const float StartY = InOutY;
	const float Height = 286.0f;

	DrawPanel(X, StartY, Width, Height, PanelBg);
	DrawSectionTitle(TEXT("Round Status"), X + 18.0f, StartY + 18.0f, AccentOrange);
	DrawDivider(X + 18.0f, StartY + 58.0f, Width - 36.0f);

	DrawLabelValue(TEXT("Phase"), BuildPhaseLabel(), X + 18.0f, StartY + 76.0f, Width - 36.0f);
	DrawLabelValue(TEXT("Timer"), FString::Printf(TEXT("%.1fs"), RoundGameState->GetRemainingPhaseTime()), X + 18.0f, StartY + 104.0f, Width - 36.0f);
	DrawLabelValue(TEXT("Category"), RoundGameState->GetActiveCategory().IsEmpty() ? TEXT("-") : RoundGameState->GetActiveCategory(), X + 18.0f, StartY + 132.0f, Width - 36.0f);
	DrawLabelValue(TEXT("Pair"), RoundGameState->GetActivePairId().IsNone() ? TEXT("-") : RoundGameState->GetActivePairId().ToString(), X + 18.0f, StartY + 160.0f, Width - 36.0f);

	DrawWordCard(X + 18.0f, StartY + 198.0f, Width - 36.0f, LobbyPlayerController->GetPersonalWord(), RoundGameState->GetRoundStatusText().ToString());

	if (IsValid(PlayerState))
	{
		DrawTextLine(
			FString::Printf(
				TEXT("Room %d  |  Submitted %s  |  Vote %s"),
				PlayerState->GetAssignedRoomIndex(),
				PlayerState->HasSubmittedBuild() ? TEXT("Yes") : TEXT("No"),
				PlayerState->HasLockedVote() ? TEXT("Locked") : TEXT("Open")),
			X + 18.0f,
			StartY + Height - 28.0f,
			GEngine->GetSmallFont(),
			TextMuted,
			0.95f);
	}

	InOutY = StartY + Height + 16.0f;
}

void AGuliarDebugHUD::DrawPanel(float X, float Y, float Width, float Height, const FLinearColor& Color)
{
	DrawRect(Color, X, Y, Width, Height);
	DrawRect(FLinearColor(1.0f, 1.0f, 1.0f, 0.03f), X + 1.0f, Y + 1.0f, Width - 2.0f, 2.0f);
}

void AGuliarDebugHUD::DrawDivider(float X, float Y, float Width)
{
	DrawRect(Divider, X, Y, Width, 1.0f);
}

void AGuliarDebugHUD::DrawSectionTitle(const FString& Title, float X, float Y, const FLinearColor& Accent)
{
	DrawRect(Accent, X, Y + 7.0f, 6.0f, 22.0f);
	DrawTextLine(Title, X + 16.0f, Y, GEngine->GetMediumFont(), TextPrimary, 1.0f);
}

void AGuliarDebugHUD::DrawLabelValue(const FString& Label, const FString& Value, float X, float Y, float Width)
{
	DrawTextLine(Label, X, Y, GEngine->GetSmallFont(), TextMuted, 1.0f);

	float TextWidth = 0.0f;
	float TextHeight = 0.0f;
	Canvas->StrLen(GEngine->GetSmallFont(), Value, TextWidth, TextHeight);
	DrawTextLine(Value, X + Width - TextWidth, Y, GEngine->GetSmallFont(), TextPrimary, 1.0f);
}

void AGuliarDebugHUD::DrawPlayerRow(float X, float Y, float Width, const FGuliarLobbyPlayerInfo& PlayerInfo, int32 Index)
{
	const FLinearColor RowColor = (Index % 2 == 0) ? FLinearColor(1.0f, 1.0f, 1.0f, 0.03f) : FLinearColor(1.0f, 1.0f, 1.0f, 0.06f);
	DrawRect(RowColor, X, Y, Width, 28.0f);

	DrawTextLine(PlayerInfo.DisplayName, X + 10.0f, Y + 5.0f, GEngine->GetSmallFont(), TextPrimary, 1.0f);

	const FString RoleText = PlayerInfo.bIsHost ? TEXT("HOST") : (PlayerInfo.bIsReady ? TEXT("READY") : TEXT("WAIT"));
	const FLinearColor RoleColor = PlayerInfo.bIsHost ? AccentBlue : (PlayerInfo.bIsReady ? AccentGreen : AccentYellow);
	DrawPill(X + Width - 82.0f, Y + 3.0f, 72.0f, 22.0f, RoleColor, RoleText);
}

void AGuliarDebugHUD::DrawWordCard(float X, float Y, float Width, const FString& PersonalWord, const FString& StatusText)
{
	DrawRect(FLinearColor(0.10f, 0.11f, 0.16f, 1.0f), X, Y, Width, 72.0f);
	DrawTextLine(TEXT("YOUR WORD"), X + 12.0f, Y + 10.0f, GEngine->GetSmallFont(), TextMuted, 1.0f);
	DrawTextLine(PersonalWord.IsEmpty() ? TEXT("Waiting...") : PersonalWord, X + 12.0f, Y + 30.0f, GEngine->GetMediumFont(), AccentOrange, 1.0f);
	DrawTextLine(StatusText, X + 12.0f, Y + 52.0f, GEngine->GetSmallFont(), TextMuted, 0.92f);
}

void AGuliarDebugHUD::DrawPill(float X, float Y, float Width, float Height, const FLinearColor& Color, const FString& Text)
{
	DrawRect(Color, X, Y, Width, Height);

	float TextWidth = 0.0f;
	float TextHeight = 0.0f;
	Canvas->StrLen(GEngine->GetSmallFont(), Text, TextWidth, TextHeight);
	DrawTextLine(Text, X + (Width - TextWidth) * 0.5f, Y + 5.0f, GEngine->GetSmallFont(), FLinearColor::White, 1.0f);
}

void AGuliarDebugHUD::DrawTextLine(
	const FString& Line,
	float X,
	float Y,
	UFont* Font,
	const FLinearColor& Color,
	float Scale) const
{
	FCanvasTextItem TextItem(FVector2D(X, Y), FText::FromString(Line), Font, Color);
	TextItem.Scale = FVector2D(Scale, Scale);
	TextItem.EnableShadow(FLinearColor(0.0f, 0.0f, 0.0f, 0.35f));
	Canvas->DrawItem(TextItem);
}

FString AGuliarDebugHUD::BuildPhaseLabel() const
{
	const AGuliarRoundGameState* RoundGameState = GetWorld() ? GetWorld()->GetGameState<AGuliarRoundGameState>() : nullptr;
	if (!IsValid(RoundGameState))
	{
		return TEXT("Unknown");
	}

	switch (RoundGameState->GetCurrentPhase())
	{
	case EGuliarRoundPhase::Lobby:
		return TEXT("Lobby");
	case EGuliarRoundPhase::RoleReveal:
		return TEXT("Reveal");
	case EGuliarRoundPhase::Build:
		return TEXT("Build");
	case EGuliarRoundPhase::Showcase:
		return TEXT("Showcase");
	case EGuliarRoundPhase::Discussion:
		return TEXT("Discuss");
	case EGuliarRoundPhase::Vote:
		return TEXT("Vote");
	case EGuliarRoundPhase::Result:
		return TEXT("Result");
	default:
		return TEXT("Unknown");
	}
}
