// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/PlayerController.h"
#include "Interfaces/InventoryInterface.h"
#include "Interfaces/RPGAbilitySystemInterface.h"
#include "GameplayTagContainer.h"
#include "AbilitySystem/RPGAbilityTypes.h"
#include "RPGPlayerController.generated.h"

class UInventoryComponent;
class UInventoryWidgetController;
class URPGSystemWidget;
class URPGInputConfig;
class URPGAbilitySystemComponent;
class UEquipmentManagerComponent;
class UAbilityCardManager;

/**
 * 
 */
UCLASS()
class MULTIPLAYERGAME_API ARPGPlayerController : public APlayerController, public IAbilitySystemInterface, public IInventoryInterface, public IRPGAbilitySystemInterface
{
	GENERATED_BODY()

public:
	ARPGPlayerController();

	//인게임 함수
	UUserWidget* GetRewardUIWidget();

	UFUNCTION(BlueprintCallable)
	UAbilityCardManager* GetAbilityCardManager();

	UFUNCTION(BlueprintCallable)
	FAbilityCardParams GetAbilityCardInfo(int32 AbilityID);

	UFUNCTION(BlueprintCallable)
	void ShowRewardUI();

	UFUNCTION(BlueprintCallable)
	void CreateRewardWidget();

	UFUNCTION()
	void EnableRewardWidgetClick();

	UFUNCTION(BlueprintCallable)
	void CreateOptionWidget();

	UFUNCTION(BlueprintCallable)
	void CreateDeadWidget();

	UFUNCTION(BlueprintCallable)
	void CreateInventoryWidget();

	virtual void SetupInputComponent() override;

	//서버 함수

	UFUNCTION(Client, Reliable)
	void Client_ShowRewardUI();

	/*Implement Inventory Interface*/
	virtual UInventoryComponent* GetInventoryComponent_Implementation() override;

	/*Implement RPGAbilitySystem Interface*/
	virtual void SetDynamicProjectile_Implementation(const FGameplayTag& ProjectileTag, int32 AbilityLevel) override;

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	UInventoryWidgetController* GetInventoryWidgetController();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const;

protected:

	virtual void BeginPlay() override;

	void AbilityInputPressed(FGameplayTag InputTag);
	void AbilityInputReleased(FGameplayTag InputTag);

private:

	UPROPERTY()
	UAbilityCardManager* CardManager;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"), Replicated)
	TObjectPtr<URPGAbilitySystemComponent> RPGAbilitySystemComp;

	UPROPERTY(EditDefaultsOnly, Category = "Cutsom Values Input")
	TObjectPtr<URPGInputConfig> RPGInputConfig;

	UPROPERTY(VisibleAnywhere , BlueprintReadOnly, meta = (AllowPrivateAccess = "true"), Replicated)
	TObjectPtr<UInventoryComponent> InventoryComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UEquipmentManagerComponent> EquipmentComponent;
	
	UPROPERTY()
	TObjectPtr<UInventoryWidgetController> InventoryWidgetController;

	UPROPERTY(EditDefaultsOnly, Category = "Custom Values Widgets")
	TSubclassOf<UInventoryWidgetController> InventoryWidgetControllerClass;

	UPROPERTY(BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<URPGSystemWidget> InventoryWidget;

	UPROPERTY(EditDefaultsOnly, Category = "Custom Values Widgets")
	TSubclassOf<URPGSystemWidget> InventoryWidgetClass;

	UPROPERTY(BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UUserWidget> RewardWidget;

	UPROPERTY(EditDefaultsOnly, Category = "Custom Values Widgets")
	TSubclassOf<UUserWidget> RewardWidgetClass;

	UPROPERTY(BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UUserWidget> OptionWidget;

	UPROPERTY(EditDefaultsOnly, Category = "Custom Values Widgets")
	TSubclassOf<UUserWidget> OptionWidgetClass;

	UPROPERTY(BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UUserWidget> DeadWidget;

	UPROPERTY(EditDefaultsOnly, Category = "Custom Values Widgets")
	TSubclassOf<UUserWidget> DeadWidgetClass;

	URPGAbilitySystemComponent* GetRPGAbilitySystemComponent();

	void BindCallbacksToDependecies();

};
