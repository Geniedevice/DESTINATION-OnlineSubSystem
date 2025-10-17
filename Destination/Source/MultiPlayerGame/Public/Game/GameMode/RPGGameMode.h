// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameMode.h"
#include "RPGGameMode.generated.h"

class UProjectileInfo;
class UCharacterClassInfo;
class UAbilityCardInfo;
class AAIControllerPoolManager;
/**
 * 
 */
UCLASS()
class MULTIPLAYERGAME_API ARPGGameMode : public AGameMode
{
	GENERATED_BODY()

public:

	UCharacterClassInfo* GetCharacterClassDefaultInfo() const;
	UProjectileInfo* GetProjectileInfo() const;
	UAbilityCardInfo* GetAbilityCardInfo() const;
	AAIControllerPoolManager* GetAIControllerPoolManager() const;

protected:
	virtual void BeginPlay() override;
	virtual void PostLogin(APlayerController* NewPlayer);

private:
	UPROPERTY(EditDefaultsOnly, Category = "Custom Values Class Defaults")
	TObjectPtr<UCharacterClassInfo> ClassDefaults;

	UPROPERTY(EditDefaultsOnly, Category = "Custom Values Projectiles")
	TObjectPtr<UProjectileInfo> ProjectileInfo;

	UPROPERTY(EditDefaultsOnly, Category = "Custom Values AbilityCard")
	TObjectPtr<UAbilityCardInfo> AbilityCardInfo;

	UPROPERTY(EditDefaultsOnly, Category = "Custom Values AIManager")
	TObjectPtr<AAIControllerPoolManager> AIPoolManager;
	
};
