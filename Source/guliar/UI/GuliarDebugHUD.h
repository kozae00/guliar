#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "GuliarDebugHUD.generated.h"

UCLASS()
class GULIAR_API AGuliarDebugHUD : public AHUD
{
	GENERATED_BODY()

public:
	virtual void DrawHUD() override;

private:
	void DrawBackdrop();
	void DrawHeaderBar(
		const class AGuliarLobbyGameState* LobbyGameState,
		const class AGuliarRoundGameState* RoundGameState,
		const class AGuliarLobbyPlayerController* LobbyPlayerController);
	void DrawLobbyPanel(
		float X,
		float& InOutY,
		float Width,
		const class AGuliarLobbyGameState* LobbyGameState,
		const class AGuliarLobbyPlayerController* LobbyPlayerController);
	void DrawRoundPanel(
		float X,
		float& InOutY,
		float Width,
		const class AGuliarRoundGameState* RoundGameState,
		const class AGuliarLobbyPlayerController* LobbyPlayerController,
		const class AGuliarPlayerState* PlayerState);
	void DrawPanel(float X, float Y, float Width, float Height, const FLinearColor& Color);
	void DrawDivider(float X, float Y, float Width);
	void DrawSectionTitle(const FString& Title, float X, float Y, const FLinearColor& Accent);
	void DrawLabelValue(const FString& Label, const FString& Value, float X, float Y, float Width);
	void DrawPlayerRow(float X, float Y, float Width, const struct FGuliarLobbyPlayerInfo& PlayerInfo, int32 Index);
	void DrawWordCard(float X, float Y, float Width, const FString& PersonalWord, const FString& StatusText);
	void DrawPill(float X, float Y, float Width, float Height, const FLinearColor& Color, const FString& Text);
	void DrawTextLine(const FString& Line, float X, float Y, UFont* Font, const FLinearColor& Color, float Scale) const;
	FString BuildPhaseLabel() const;
};
