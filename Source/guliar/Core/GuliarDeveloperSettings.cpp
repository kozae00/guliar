#include "GuliarDeveloperSettings.h"

UGuliarDeveloperSettings::UGuliarDeveloperSettings()
	: DesignDocumentPageUrl(TEXT("https://app.notion.com/p/3af7028ae26c80c78a92fa8e66ccb6e3#58f46c94271d4b85817be87293731faf"))
	, TargetEngineVersion(TEXT("5.6.1"))
	, DefaultContentRoot(TEXT("/Game/MechaLiar"))
	, RecommendedMinPlayers(4)
	, RecommendedMaxPlayers(8)
	, bAllowDevelopmentStartWithFewerPlayers(true)
	, LobbyMapPath(TEXT("/Game/MechaLiar/Maps/L_Lobby.L_Lobby"))
	, GameMapPath(TEXT("/Game/MechaLiar/Maps/L_Game.L_Game"))
	, WordPairsTable(TEXT("/Game/MechaLiar/Data/Words/DT_WordPairs.DT_WordPairs"))
	, RoleRevealDurationSeconds(8.0f)
	, BuildDurationSeconds(180.0f)
	, ShowcaseDurationSeconds(30.0f)
	, DiscussionDurationSeconds(120.0f)
	, VoteDurationSeconds(45.0f)
	, ResultDurationSeconds(15.0f)
	, MaxPiecesPerPlayer(40)
	, MinPieceScale(0.5f)
	, MaxPieceScale(1.5f)
{
}

FName UGuliarDeveloperSettings::GetCategoryName() const
{
	return TEXT("Project");
}
