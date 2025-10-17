// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/CharacterBase.h"
#include "Character/EnemyBase.h"
#include "AbilitySystemInterface.h"
#include "Interfaces/RPGAbilitySystemInterface.h"
#include "Zombie.generated.h"

class UGameplayAbility;
class URPGAttributeSet;
class URPGAbilitySystemComponent;
class AHitActorBase;

/**
 * 
 */
UCLASS()
class MULTIPLAYERGAME_API AZombie : public AEnemyBase
{
	GENERATED_BODY()

public:

	AZombie();

	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Abilities")
	TSubclassOf<UGameplayAbility> ZombieAttackAbility;  // 좀비 공격 어빌리티

	UFUNCTION(BlueprintCallable, Category = "Zombie")
	virtual void AttackAbility();

	UFUNCTION(BlueprintCallable, Category = "Zombie")
	virtual void EndAttackAbility();
};
