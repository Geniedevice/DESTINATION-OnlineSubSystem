// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/Zombie.h"

#include "HitActor/HitActorBase.h"
#include "AbilitySystem/Abilities/ZombieProjectileAbility.h"
#include "AbilitySystem/RPGAbilitySystemComponent.h"
#include "AbilitySystem/AttributeSet/RPGAttributeSet.h"
#include "Libraries/RPGAbilitySystemLibrary.h"
#include "Data/CharacterClassInfo.h"
#include "AIController.h"
#include "Net/UnrealNetwork.h"
#include "Components/BoxComponent.h"

AZombie::AZombie()
{
    PrimaryActorTick.bCanEverTick = false;
   /* AAIController* AIC = Cast<AAIController>(this->GetController());
    if (!AIC)
    {
        AIC = GetWorld()->SpawnActor<AAIController>(AIControllerClass);
        if (AIC)
        {
            AIC->Possess(this);
        }
    }*/
}

void AZombie::BeginPlay()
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

void AZombie::AttackAbility()
{
    if (GetAbilitySystemComponent())
    {
        GetAbilitySystemComponent()->TryActivateAbilityByClass(ZombieAttackAbility);
    }
}

void AZombie::EndAttackAbility()
{
    // 모든 어빌리티를 가져옴
    for (FGameplayAbilitySpec& Spec : GetAbilitySystemComponent()->GetActivatableAbilities())
    {
        if (UZombieProjectileAbility* ProjectileAbility = Cast<UZombieProjectileAbility>(Spec.Ability))
        {
            // 비활성화 호출
            ProjectileAbility->DeactiveProjectile();
            break; // 여러 개 있으면 첫 번째 것만 처리
        }
    }
}


