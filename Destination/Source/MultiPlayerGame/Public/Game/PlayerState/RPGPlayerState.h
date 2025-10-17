// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/PlayerState.h"
#include "RPGPlayerState.generated.h"

class URPGAttributeSet;
class URPGAbilitySystemComponent;
class UProjectileInfo;
class UCharacterClassInfo;
class UAbilityCardInfo;
/**
 * 
 */
UCLASS()
class MULTIPLAYERGAME_API ARPGPlayerState : public APlayerState, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	ARPGPlayerState();

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	UFUNCTION(BlueprintPure)
	URPGAbilitySystemComponent* GetRPGAbilitySystemComponent() const;

	UFUNCTION(BlueprintPure)
	URPGAttributeSet* GetRPGAttributes() const;

	UFUNCTION(BlueprintCallable)
	UProjectileInfo* GetProjectileInfo() const { return ProjectileInfo; }

	UFUNCTION(BlueprintCallable)
	UAbilityCardInfo* GetAbilityCardInfo() const { return AbilityCardInfo; }

	void SetProjectileInfo(UProjectileInfo* NewInfo) { ProjectileInfo = NewInfo; }

	void SetAbilityCardInfo(UAbilityCardInfo* NewInfo) { AbilityCardInfo = NewInfo; }

	UPROPERTY(Replicated, BlueprintReadWrite, Category = "Stats")
	int32 ZombieKillCount = 0;

	UPROPERTY(Replicated, BlueprintReadWrite, Category = "Stats")
	float TotalTime = 0;

protected:
	UPROPERTY(Replicated)
	UProjectileInfo* ProjectileInfo;

	UPROPERTY(Replicated)
	UAbilityCardInfo* AbilityCardInfo;

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	TObjectPtr<URPGAbilitySystemComponent> RPGAbilitySystemComp;

	UPROPERTY(BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	TObjectPtr<URPGAttributeSet> RPGAttributes;
	
};
