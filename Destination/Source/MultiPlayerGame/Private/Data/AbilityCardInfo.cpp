// Fill out your copyright notice in the Description page of Project Settings.


#include "Data/AbilityCardInfo.h"

FAbilityCardParams UAbilityCardInfo::GetAbilityCardInfo(int32 AbilityID)
{
    if (AbilityCardInfoMap.Contains(AbilityID))
    {
        return *AbilityCardInfoMap.Find(AbilityID); // Key에 해당하는 Value 반환
    }
    return FAbilityCardParams(); // 기본값 반환
}
