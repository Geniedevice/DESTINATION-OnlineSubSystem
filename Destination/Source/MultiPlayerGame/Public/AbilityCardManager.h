#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "Data/AbilityCardInfo.h"
#include "AbilitySystem/RPGAbilityTypes.h"
#include "AbilityCardManager.generated.h"


UCLASS(Blueprintable)
class MULTIPLAYERGAME_API UAbilityCardManager : public UObject
{
	GENERATED_BODY()

public:

	UPROPERTY()
	UAbilityCardInfo* CardInfoAsset;

	UPROPERTY(BlueprintReadWrite)
	TMap<int, FAbilityCardParams> RuntimeCards;

	UFUNCTION(BlueprintCallable)
	void Initialize(UAbilityCardInfo* InDataAsset);

	UFUNCTION(BlueprintCallable)
	void LevelUpCard(int32 CardID);

};
