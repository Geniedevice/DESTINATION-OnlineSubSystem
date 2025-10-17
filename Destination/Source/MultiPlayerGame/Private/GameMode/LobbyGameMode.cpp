// Fill out your copyright notice in the Description page of Project Settings.


#include "GameMode/LobbyGameMode.h"
#include "TimerManager.h"
#include "GameInstance/PlayerGameInstance.h"
#include <Net/UnrealNetwork.h>
#include "GameFramework/PlayerStart.h" 
#include "Game/GameState/LobbyGameState.h"

void ALobbyGameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);
	++NumberOfPlayers;

	ALobbyGameState* LobbyGameState = GetGameState<ALobbyGameState>();
	if (LobbyGameState)
	{
		// GameState의 복제 변수 값을 서버에서 직접 변경합니다.
		LobbyGameState->CurrentPlayers++;
	}
}

void ALobbyGameMode::Logout(AController* Exiting)
{
	Super::Logout(Exiting);
	--NumberOfPlayers;

	ALobbyGameState* LobbyGameState = GetGameState<ALobbyGameState>();
	if (LobbyGameState)
	{
		// GameState의 복제 변수 값을 서버에서 직접 변경합니다.
		LobbyGameState->CurrentPlayers--;
	}
}

void ALobbyGameMode::StartGame()
{
	auto GameInstance = Cast<UPlayerGameInstance>(GetGameInstance());
	if (GameInstance == nullptr) return;

	GameInstance->StartSession();

	UWorld* World = GetWorld();
	if (!ensure(World != nullptr)) return;

	bUseSeamlessTravel = false;
	bool bSuccess = World->ServerTravel("/Game/ThirdPerson/Maps/MainGame?listen");

	if (!bSuccess)
	{
		UE_LOG(LogTemp, Error, TEXT("ServerTravel failed."));
	}
}

void ALobbyGameMode::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ALobbyGameMode, NumberOfPlayers);
}
