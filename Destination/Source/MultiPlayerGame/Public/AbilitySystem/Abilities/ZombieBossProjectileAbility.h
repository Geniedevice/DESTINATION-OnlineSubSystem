// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/ProjectileAbility.h"
#include "AbilitySystem/Abilities/RPGDamageAbility.h"
#include "AbilitySystem/RPGAbilityTypes.h"
#include "ZombieBossProjectileAbility.generated.h"

class AHitActorBase;

/**
 * 
 */
UCLASS()
class MULTIPLAYERGAME_API UZombieBossProjectileAbility : public URPGDamageAbility
{
	GENERATED_BODY()

public:

	UZombieBossProjectileAbility();

	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	virtual void OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;

	UFUNCTION(BlueprintCallable)
	void DeactiveProjectile();

	UPROPERTY()
	TObjectPtr<AActor> AvatarActorFromInfo;

	UPROPERTY(EditDefaultsOnly, Category = "Custom Values Projectile")
	TSubclassOf<AHitActorBase> HitBoxClass;

	UPROPERTY()
	AHitActorBase* SpawnedLeftProjectile = nullptr;

	UPROPERTY()
	AHitActorBase* SpawnedRightProjectile = nullptr;

	UFUNCTION(BlueprintCallable)
	virtual void SpawnProjectile();

};
