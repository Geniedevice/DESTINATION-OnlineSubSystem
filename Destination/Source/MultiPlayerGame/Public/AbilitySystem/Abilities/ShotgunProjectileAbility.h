// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/ProjectileAbility.h"
#include "ShotgunProjectileAbility.generated.h"

/**
 * 
 */
UCLASS()
class MULTIPLAYERGAME_API UShotgunProjectileAbility : public UProjectileAbility
{
	GENERATED_BODY()

public:

	UShotgunProjectileAbility();

	virtual void SpawnProjectile() override;

	virtual void FireProjectileTimerCallback() override;

protected:

	virtual void OnInputPressed() override;
};
