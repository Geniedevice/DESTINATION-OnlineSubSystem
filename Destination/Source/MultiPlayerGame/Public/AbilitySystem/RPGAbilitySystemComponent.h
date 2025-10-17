// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "GameplayTagContainer.h"
#include "RPGAbilitySystemComponent.generated.h"

struct FRPGEquipmentEntry;
struct FProjectileParams;

DECLARE_MULTICAST_DELEGATE(FOnAttributesGiven);
/**
 * 
 */
UCLASS()
class MULTIPLAYERGAME_API URPGAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()
	
public:
	FOnAttributesGiven OnAttributesGiven;

	TSet<FGameplayAbilitySpecHandle> QueuedInputPressedHandles;

	void AddCharacterAbilities(const TArray<TSubclassOf<UGameplayAbility>>& AbilitiesToGrant);
	void AddCharacterPassiveAbilities(const TArray<TSubclassOf<UGameplayAbility>>& PassivesToGrant);
	void InitializeDefaultAttributes(const TSubclassOf<UGameplayEffect>& AttributeEffect);

	void AbilityInputPressed(FGameplayTag& InputTag);
	void AbilityInputReleased(FGameplayTag& InputTag);

	void SetDynamicProjectile(const FGameplayTag& ProjectileTag, int32 AbilityLevel = 1);

	void AddEquipmentEffects(FRPGEquipmentEntry* EquipmentEntry);
	void RemoveEquipmentEffects(FRPGEquipmentEntry* EquipmentEntry);
	void AddEquipmentAbility(FRPGEquipmentEntry* EquipmentEntry);
	void RemoveEquipmentAbility(const FRPGEquipmentEntry* EquipmentEntry);

public:
	UPROPERTY(Replicated)
	FGameplayTag CurrentProjectileTag;

	FGameplayTag GetCurrentProjectileTag() const { return CurrentProjectileTag; }

	void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const;

private:

	FGameplayAbilitySpecHandle ActiveProjectileAbility;

	UPROPERTY(EditDefaultsOnly, Category = "Custom Values Projectile Ability")
	TSubclassOf<UGameplayAbility> DynamicProjectileAbility;

	FGameplayAbilitySpecHandle GrantEquipmentAbility(const FRPGEquipmentEntry* EquipmentEntry);

	UFUNCTION(Server, Reliable)
	void ServerSetDynamicProjectile(const FGameplayTag& ProjectileTag, int32 AbilityLevel);
};
