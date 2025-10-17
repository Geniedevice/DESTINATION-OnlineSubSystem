// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Character/CharacterBase.h"
#include "AbilitySystemInterface.h"
#include "Logging/LogMacros.h"
#include "Interfaces/RPGAbilitySystemInterface.h"
#include "MultiPlayerGameCharacter.generated.h"

class URPGAttributeSet;
class URPGAbilitySystemComponent;
class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;
struct FInputActionValue;

DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

UCLASS(config = Game)
class AMultiPlayerGameCharacter : public ACharacterBase, public IAbilitySystemInterface, public IRPGAbilitySystemInterface
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = Camera, meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputMappingContext* DefaultMappingContext;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* JumpAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* MoveAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* LookAction;

public:
	AMultiPlayerGameCharacter();

	UFUNCTION(BlueprintCallable)
	void UpgradeSniper();

	UFUNCTION(BlueprintCallable)
	void UpgradeShotgun();

	UFUNCTION(BlueprintCallable)
	void UpgradeMinigun();

	UFUNCTION(BlueprintCallable)
	void UpgradeBazooka();

	UFUNCTION(BlueprintCallable)
	int GetSniper();

	UFUNCTION(BlueprintCallable)
	int GetShotgun();

	UFUNCTION(BlueprintCallable)
	int GetMinigun();

	UFUNCTION(BlueprintCallable)
	int GetBazooka();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Input, meta = (AllowPrivateAccess = "true"))
	float ImpulseForce;

	/* Implement RPGAbilitySystemInterface */
	virtual USceneComponent* GetDynamicSpawnPoint_Implementation() override;

	virtual void PossessedBy(AController* NewController) override;
	virtual void OnRep_PlayerState() override;

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	void TryInitASC();

protected:

	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
		
	virtual void InitAbilityActorInfo() override;
	virtual void BindCallbacksToDependncies() override;
	virtual void InitClassDefaults() override;
	virtual void BroadcastInitialValues() override;

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void BeginPlay() override;

private:
	//½ºÅÝ
	UPROPERTY()
	int SniperStat = 0;

	UPROPERTY()
	int ShotgunStat = 0;

	UPROPERTY()
	int MinigunStat = 0;

	UPROPERTY()
	int BazookaStat = 0;

	UPROPERTY(VisibleAnywhere, meta = (AllowPrivateAccess = true))
	TObjectPtr<USceneComponent> DynamicProjectilesSpawnPoint;

	UPROPERTY(BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	TObjectPtr<URPGAbilitySystemComponent> RPGAbilitySystemComp;

	UPROPERTY(BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	TObjectPtr<URPGAttributeSet> RPGAttributes;

public:
	/** Returns CameraBoom subobject **/
	FORCEINLINE class USpringArmComponent* GetCameraBoom() const { return CameraBoom; }
	/** Returns FollowCamera subobject **/
	FORCEINLINE class UCameraComponent* GetFollowCamera() const { return FollowCamera; }
};

