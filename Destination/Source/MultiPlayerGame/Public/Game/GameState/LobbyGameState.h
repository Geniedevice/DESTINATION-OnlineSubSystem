// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "LobbyGameState.generated.h"

/**
 * 
 */
UCLASS()
class MULTIPLAYERGAME_API ALobbyGameState : public AGameStateBase
{
	GENERATED_BODY()
	
public:
	// 이 변수는 서버에서 변경되면 모든 클라이언트에게 자동으로 동기화됩니다.
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "PlayerCount")
	int32 CurrentPlayers;

protected:
	// 변수 복제 설정을 위해 오버라이드합니다.
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

};
