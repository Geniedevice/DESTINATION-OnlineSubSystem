// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/BossZombie.h"

#include "HitActor/HitActorBase.h"
#include "AbilitySystem/Abilities/ZombieBossProjectileAbility.h"
#include "AbilitySystem/RPGAbilitySystemComponent.h"
#include "AbilitySystem/AttributeSet/RPGAttributeSet.h"
#include "Libraries/RPGAbilitySystemLibrary.h"
#include "Data/CharacterClassInfo.h"
#include "AIController.h"
#include "Net/UnrealNetwork.h"
#include "Components/BoxComponent.h"

ABossZombie::ABossZombie()
{
    PrimaryActorTick.bCanEverTick = false;
}

void ABossZombie::BeginPlay()
{
    Super::BeginPlay();

    if (HasAuthority()) 
    {
        if (GetAbilitySystemComponent() && ZombieAttackAbility)
        {
            FGameplayAbilitySpec AbilitySpec(ZombieAttackAbility, 1, INDEX_NONE);
            GetAbilitySystemComponent()->GiveAbility(AbilitySpec);
        }
    }
}

void ABossZombie::AttackAbility()
{
    if (GetAbilitySystemComponent())
    {
        GetAbilitySystemComponent()->TryActivateAbilityByClass(ZombieAttackAbility);
    }
}

void ABossZombie::EndAttackAbility()
{
    // 모든 어빌리티를 가져옴
    for (FGameplayAbilitySpec& Spec : GetAbilitySystemComponent()->GetActivatableAbilities())
    {
        if (UZombieBossProjectileAbility* ProjectileAbility = Cast<UZombieBossProjectileAbility>(Spec.Ability))
        {
            // 비활성화 호출
            ProjectileAbility->DeactiveProjectile();
            break; // 여러 개 있으면 첫 번째 것만 처리
        }
    }
}
