// Fill out your copyright notice in the Description page of Project Settings.

#include "Game/GameMode/RPGGameMode.h"

#include "AI/AIControllerPoolManager.h"
#include "Game/PlayerState/RPGPlayerState.h"
#include <Net/UnrealNetwork.h>

void ARPGGameMode::BeginPlay()
{
    Super::BeginPlay();

	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	AIPoolManager = GetWorld()->SpawnActor<AAIControllerPoolManager>(AAIControllerPoolManager::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator, SpawnParams);
}

void ARPGGameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);

	if (ARPGPlayerState* PS = Cast<ARPGPlayerState>(NewPlayer->PlayerState))
	{
		PS->SetProjectileInfo(GetProjectileInfo()); // GameMode에서 가지고 있던 정보 복사
		PS->SetAbilityCardInfo(GetAbilityCardInfo());
	}
}


UCharacterClassInfo* ARPGGameMode::GetCharacterClassDefaultInfo() const
{
	return ClassDefaults;
}

UProjectileInfo* ARPGGameMode::GetProjectileInfo() const
{
	return ProjectileInfo;
}

UAbilityCardInfo* ARPGGameMode::GetAbilityCardInfo() const
{
	return AbilityCardInfo;
}

AAIControllerPoolManager* ARPGGameMode::GetAIControllerPoolManager() const
{
	return AIPoolManager;
}
