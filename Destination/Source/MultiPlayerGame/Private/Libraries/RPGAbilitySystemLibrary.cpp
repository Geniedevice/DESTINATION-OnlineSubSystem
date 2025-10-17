// Fill out your copyright notice in the Description page of Project Settings.


#include "Libraries/RPGAbilitySystemLibrary.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "GameplayEffectTypes.h"
#include "AbilitySystem/RPGAbilityTypes.h"
#include "AbilitySystem/RPGGameplayTags.h"
#include "Game/GameMode/RPGGameMode.h"
#include "Kismet/GameplayStatics.h"
#include "Game/PlayerState/RPGPlayerState.h"

UCharacterClassInfo* URPGAbilitySystemLibrary::GetCharacterClassDefaultInfo(const UObject* WorldContextObject)
{
    if (const ARPGGameMode* RPGGameMode = Cast<ARPGGameMode>(UGameplayStatics::GetGameMode(WorldContextObject)))
    {
        return RPGGameMode->GetCharacterClassDefaultInfo();
    }

    return nullptr;
}

UProjectileInfo* URPGAbilitySystemLibrary::GetProjectileInfo(const UObject* WorldContextObject)
{
    if (const APlayerController* PC = UGameplayStatics::GetPlayerController(WorldContextObject, 0))
    {
        if (const ARPGPlayerState* PS = PC->GetPlayerState<ARPGPlayerState>())
        {
            return PS->GetProjectileInfo();
        }
    }

    return nullptr;
}

UAbilityCardInfo* URPGAbilitySystemLibrary::GetAbilityCardInfo(const UObject* WorldContextObject)
{
    if (!WorldContextObject) return nullptr;

    // WorldContextObject가 Actor인지 확인
    const AActor* Actor = Cast<AActor>(WorldContextObject);
    if (Actor)
    {
        const APawn* Pawn = Cast<APawn>(Actor);
        if (Pawn)
        {
            if (const ARPGPlayerState* RPGPS = Cast<ARPGPlayerState>(Pawn->GetPlayerState()))
            {
                return RPGPS->GetAbilityCardInfo();
            }
        }
    }

    // Fallback: PlayerController 기반 (에디터나 싱글용)
    if (const APlayerController* PC = UGameplayStatics::GetPlayerController(WorldContextObject, 0))
    {
        const ARPGPlayerState* PS = PC->GetPlayerState<ARPGPlayerState>();
        if (PS)
        {
            return PS->GetAbilityCardInfo();
        }
    }
    /*if (const ARPGGameMode* RPGGameMode = Cast<ARPGGameMode>(UGameplayStatics::GetGameMode(WorldContextObject)))
    {
        return RPGGameMode->GetAbilityCardInfo();
    }*/

    return nullptr;
}

AAIControllerPoolManager* URPGAbilitySystemLibrary::GetAIPoolManagerInfo(const UObject* WorldContextObject)
{
    if (const ARPGGameMode* RPGGameMode = Cast<ARPGGameMode>(UGameplayStatics::GetGameMode(WorldContextObject)))
    {
        return RPGGameMode->GetAIControllerPoolManager();
    }

    return nullptr;
}

void URPGAbilitySystemLibrary::ApplyDamageEffect(const FDamageEffectInfo& DamageEffectInfo)
{
    FGameplayEffectContextHandle ContextHandle = DamageEffectInfo.SourceASC->MakeEffectContext();
    ContextHandle.AddSourceObject(DamageEffectInfo.AvatarActor);

    FGameplayEffectSpecHandle SpecHandle = DamageEffectInfo.SourceASC->MakeOutgoingSpec(DamageEffectInfo.DamageEffect, DamageEffectInfo.AbilityLevel, ContextHandle);

    UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, RPGGameplayTags::Combat::Data_Damage, DamageEffectInfo.BaseDamage);
    if (IsValid(DamageEffectInfo.TargetASC))
    {
        DamageEffectInfo.TargetASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
    }
}
