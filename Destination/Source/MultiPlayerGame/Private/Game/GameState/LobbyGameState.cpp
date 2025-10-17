// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/GameState/LobbyGameState.h"
#include "Net/UnrealNetwork.h" 

void ALobbyGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(ALobbyGameState, CurrentPlayers);
}
