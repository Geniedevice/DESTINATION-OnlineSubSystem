// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "AbilitySystem/RPGAbilityTypes.h"
#include "AbilityCardInfo.generated.h"

/**
 * 
 */
UCLASS()
class MULTIPLAYERGAME_API UAbilityCardInfo : public UDataAsset
{
	GENERATED_BODY()
	
public:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TMap<int, FAbilityCardParams> AbilityCardInfoMap;

	UFUNCTION(BlueprintCallable, Category = "Ability")
	FAbilityCardParams GetAbilityCardInfo(int32 AbilityID);
};
