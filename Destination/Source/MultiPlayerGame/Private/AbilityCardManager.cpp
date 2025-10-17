#include "AbilityCardManager.h"
#include "GameplayTagContainer.h"
#include "AbilitySystem/RPGAbilityTypes.h"
#include "Net/UnrealNetwork.h"

void UAbilityCardManager::Initialize(UAbilityCardInfo* InDataAsset)
{
	CardInfoAsset = InDataAsset;
	RuntimeCards.Empty();

	for (const auto& Elem : InDataAsset->AbilityCardInfoMap)
	{
		int32 CardID = Elem.Key;
		const FAbilityCardParams& Params = Elem.Value;
		
		FAbilityCardParams Data;
		Data.AbilityName = Params.AbilityName;
		Data.LevelNames = Params.LevelNames;
		
		Data.AbilityDescription = Params.AbilityDescription;
		Data.LevelDescriptions = Params.LevelDescriptions;
		
		Data.AbilityValue = Params.AbilityValue;
		Data.MaxLevel = Params.MaxLevel;
		
		Data.bEquipment = false;
		
		Data.Icon = Params.Icon;
		Data.LevelIcons = Params.LevelIcons;

		RuntimeCards.Add(CardID, Data);
	}
}

void UAbilityCardManager::LevelUpCard(int32 CardID)
{
	if (FAbilityCardParams* Card = RuntimeCards.Find(CardID))
	{
		Card->AbilityValue++;
		const FAbilityCardParams* BaseParams = CardInfoAsset->AbilityCardInfoMap.Find(CardID);
		if (BaseParams)
		{
			 
		}
	}
}