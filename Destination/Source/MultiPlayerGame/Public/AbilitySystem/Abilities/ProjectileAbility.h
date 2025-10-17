// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/RPGDamageAbility.h"
#include "AbilitySystem/RPGAbilityTypes.h"
#include "ProjectileAbility.generated.h"

/**
 * 
 */
UCLASS()
class MULTIPLAYERGAME_API UProjectileAbility : public URPGDamageAbility
{
	GENERATED_BODY()
	
public:

	UProjectileAbility();

	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	virtual void OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
	virtual void InputPressed(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo) override;
	virtual void InputReleased(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo) override;

	void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const;
	
	UFUNCTION(BlueprintCallable)
	virtual void SpawnProjectile();

	// 연속 발사를 위한 타이머 함수
	UFUNCTION(BlueprintCallable)
	virtual void FireProjectileTimerCallback();

	UFUNCTION(Server, Reliable)
	void Server_SpawnProjectile();

	UPROPERTY(EditDefaultsOnly, Category = "Custom Values Projectile", Replicated)
	FGameplayTag ProjectileToSpawnTag;

	// 딜레이 시간 (0.5초 등 원하는 값으로 설정)
	UPROPERTY(EditDefaultsOnly, Category = "Custom Values Projectile", Replicated)
	float ProjectileDelay = 0.5f; // 예: 0.5초

protected:

	UPROPERTY()
	TObjectPtr<AActor> AvatarActorFromInfo;

	UPROPERTY(Replicated)
	FProjectileParams CurrentProjectileParams;

	// 타이머 핸들 추가
	FTimerHandle ProjectileTimerHandle;

	virtual void OnInputPressed();
	virtual void OnInputReleased();

	UFUNCTION(Server, Reliable)
	void Server_StartFiring();

	UFUNCTION(Server, Reliable)
	void Server_StopFiring();
};
