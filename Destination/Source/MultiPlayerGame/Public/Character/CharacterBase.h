// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "GameFramework/Character.h"
#include "CharacterBase.generated.h"

UCLASS()
class MULTIPLAYERGAME_API ACharacterBase : public ACharacter
{
	GENERATED_BODY()

public:
	ACharacterBase();

	UFUNCTION(BlueprintImplementableEvent)
	void OnHealthChanged(float CurrentHealth, float MacHealth);

	UFUNCTION(BlueprintImplementableEvent)
	void OnManaChanged(float CurrentMana, float MacMana);

	UFUNCTION(BlueprintImplementableEvent)
	void OnShieldChanged(float CurrentShield, float MacShield);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Custom Values Character Info")
	bool Dead;

protected:
	virtual void BeginPlay() override;
	virtual void InitAbilityActorInfo();
	virtual void BindCallbacksToDependncies();
	virtual void InitClassDefaults();

	UFUNCTION(BlueprintCallable)
	virtual void BroadcastInitialValues();

	UPROPERTY(EditAnywhere, Category = "Custom Values Character Info")
	FGameplayTag CharacterTag;
};
