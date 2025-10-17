// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/RPGDamageAbility.h"
#include "AbilitySystem/RPGAbilityTypes.h"
#include "SniperProjectileAbility.generated.h"

/**
 * 
 */
UCLASS()
class MULTIPLAYERGAME_API USniperProjectileAbility : public URPGDamageAbility
{
	GENERATED_BODY()

public:

	USniperProjectileAbility();

	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	virtual void OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
	virtual void InputPressed(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo) override;
	virtual void InputReleased(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo) override;

	UFUNCTION(BlueprintCallable)
	virtual void SpawnProjectile();

	// 연속 발사를 위한 타이머 함수
	UFUNCTION(BlueprintCallable)
	virtual void FireProjectileTimerCallback();

	UPROPERTY(EditDefaultsOnly, Category = "Custom Values Projectile")
	FGameplayTag ProjectileToSpawnTag;

	// 딜레이 시간 (0.5초 등 원하는 값으로 설정)
	UPROPERTY(EditDefaultsOnly, Category = "Custom Values Projectile")
	float ProjectileDelay = 0.5f; // 예: 0.5초

protected:

	UPROPERTY()
	TObjectPtr<AActor> AvatarActorFromInfo;

	FProjectileParams CurrentProjectileParams;

	// 타이머 핸들 추가
	FTimerHandle ProjectileTimerHandle;

	virtual void OnInputPressed();
	virtual void OnInputReleased();

};
