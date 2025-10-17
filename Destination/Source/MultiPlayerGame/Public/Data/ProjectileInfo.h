// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "AbilitySystem/RPGAbilityTypes.h"
#include "ProjectileInfo.generated.h"

/**
 * 
 */
UCLASS()
class MULTIPLAYERGAME_API UProjectileInfo : public UDataAsset
{
	GENERATED_BODY()
	
public:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TMap<FGameplayTag, FProjectileParams> ProjectileInfoMap;
};
