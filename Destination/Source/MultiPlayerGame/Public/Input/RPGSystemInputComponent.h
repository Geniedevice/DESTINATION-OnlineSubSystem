// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnhancedInputComponent.h"
#include "RPGInputConfig.h"
#include "RPGSystemInputComponent.generated.h"

class URPGInputConfig;

/**
 * 
 */
UCLASS()
class MULTIPLAYERGAME_API URPGSystemInputComponent : public UEnhancedInputComponent
{
	GENERATED_BODY()
	
public:
	template<class UserClass, typename PressedFuncType, typename ReleasedFuncType>
	void BindAbilityActions(URPGInputConfig* InputConfig, UserClass* Object, PressedFuncType PressdFunc, ReleasedFuncType ReleasedFunc);
};

template<class UserClass, typename PressedFuncType, typename ReleasedFuncType>
inline void URPGSystemInputComponent::BindAbilityActions(URPGInputConfig* InputConfig, UserClass* Object, PressedFuncType PressdFunc, ReleasedFuncType ReleasedFunc)
{
	check(InputConfig);

	for (const FRPGInputAction& Action : InputConfig->RPGInputActions)
	{
		if (IsValid(Action.InputAction) && Action.InputTag.IsValid())
		{
			if (PressdFunc)
			{
				BindAction(Action.InputAction, ETriggerEvent::Started, Object, PressdFunc, Action.InputTag);
			}
			if (ReleasedFunc)
			{
				BindAction(Action.InputAction, ETriggerEvent::Completed, Object, ReleasedFunc, Action.InputTag);
			}
		}
	}
}
