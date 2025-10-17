// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/ZombieProjectileAbility.h"
#include "AbilitySystem/Abilities/ProjectileAbility.h"
#include "AbilitySystem/Abilities/RPGDamageAbility.h"
#include "AbilitySystem/RPGAbilityTypes.h"
#include "ZombieRangeProjectileAbility.generated.h"

class AHitActorBase;
/**
 * 
 */
UCLASS()
class MULTIPLAYERGAME_API UZombieRangeProjectileAbility : public UZombieProjectileAbility
{
	GENERATED_BODY()

public:

	UZombieRangeProjectileAbility();

	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	virtual void OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;

	virtual void SpawnProjectile() override;
	
};
