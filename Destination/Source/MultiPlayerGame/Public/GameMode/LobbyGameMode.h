// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MultiPlayerGame/MultiPlayerGameGameMode.h"
#include "LobbyGameMode.generated.h"

/**
 * 
 */
UCLASS()
class MULTIPLAYERGAME_API ALobbyGameMode : public AMultiPlayerGameGameMode
{
	GENERATED_BODY()

public:

	void PostLogin(APlayerController* NewPlayer) override;

	void Logout(AController* Exiting) override;

	UFUNCTION(BlueprintCallable)
	void StartGame();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lobby", Replicated)
	int32 NumberOfPlayers;

protected:
	// 변수 복제를 위한 함수를 오버라이드합니다.
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;


private:

	FTimerHandle GameStartTimer;
};
