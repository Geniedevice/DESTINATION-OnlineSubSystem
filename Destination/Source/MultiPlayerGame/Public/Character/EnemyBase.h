// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "Character/CharacterBase.h"
#include "EnemyBase.generated.h"

class URPGAttributeSet;
class URPGAbilitySystemComponent;
class AEnemyAIController;

/**
 * 
 */
UCLASS()
class MULTIPLAYERGAME_API AEnemyBase : public ACharacterBase, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:

	AEnemyBase();

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual URPGAttributeSet* GetAttributes() const;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	void ReviveAtLocation(const FVector& Location);
	void Reserve();

	UFUNCTION(BlueprintImplementableEvent, Category = "Monster")
	void OnRevive();

	UFUNCTION(BlueprintImplementableEvent, Category = "Monster")
	void OnDieEvent();

protected:

	virtual void BeginPlay() override;
	virtual void InitAbilityActorInfo() override;
	virtual void InitClassDefaults() override;
	virtual void BindCallbacksToDependncies() override;
	virtual void BroadcastInitialValues() override;

protected:

	UPROPERTY(BlueprintReadOnly, EditAnywhere)
	float MoveSpeed = 600.f;

	// === GAS ===
	UPROPERTY(BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	TObjectPtr<URPGAbilitySystemComponent> RPGAbilitySystemComp;

	UPROPERTY(BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	TObjectPtr<URPGAttributeSet> RPGAttributes;

	UPROPERTY()
	AEnemyAIController* CurrentAIController;

	UPROPERTY(ReplicatedUsing = OnRep_InitAttributes)
	bool bInitAttributes = false;

	UPROPERTY()
	FTimerHandle DeathHandle;

	UFUNCTION()
	void OnRep_InitAttributes();
	
};
