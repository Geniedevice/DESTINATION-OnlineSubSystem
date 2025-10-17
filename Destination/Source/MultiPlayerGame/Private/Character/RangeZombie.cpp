// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/RangeZombie.h"

#include "HitActor/HitActorBase.h"
#include "AbilitySystem/Abilities/ZombieProjectileAbility.h"
#include "AbilitySystem/RPGAbilitySystemComponent.h"
#include "AbilitySystem/AttributeSet/RPGAttributeSet.h"
#include "Libraries/RPGAbilitySystemLibrary.h"
#include "Data/CharacterClassInfo.h"
#include "AIController.h"
#include "Net/UnrealNetwork.h"
#include "Components/BoxComponent.h"
#include "HitActor/RangeHitActorBase.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "AbilitySystem/Abilities/ZombieRangeProjectileAbility.h"


ARangeZombie::ARangeZombie()
{
    PrimaryActorTick.bCanEverTick = false;
}

void ARangeZombie::BeginPlay()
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

void ARangeZombie::AttackAbility()
{
    if (GetAbilitySystemComponent())
    {
        GetAbilitySystemComponent()->TryActivateAbilityByClass(ZombieAttackAbility);
    }
}

void ARangeZombie::FireAttack()
{
    if (IsValid(ZombieAttackAbility))
    {
        UAbilitySystemComponent* ASC = GetAbilitySystemComponent(); // 너의 좀비 객체에서 가져온 ASC

        // 2. ASC에서 해당 클래스에 해당하는 Spec 찾기
        for (const FGameplayAbilitySpec& Spec : ASC->GetActivatableAbilities())
        {
            if (Spec.Ability && Spec.Ability->GetClass() == ZombieAttackAbility)
            {
                UGameplayAbility* AbilityInstance = ASC->FindAbilitySpecFromHandle(Spec.Handle)->GetPrimaryInstance();

                // 3. Cast 해서 SpawnedProjectile 가져오기
                if (UZombieRangeProjectileAbility* RangeAbility = Cast<UZombieRangeProjectileAbility>(AbilityInstance))
                {
                    AHitActorBase* SpawnedProjectile = RangeAbility->SpawnedProjectile;
                    if (SpawnedProjectile)
                    {
                        // 타겟 방향 계산
                        APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
                        if (!PlayerPawn) return;


                        // 발사
                        if (UProjectileMovementComponent* Movement = SpawnedProjectile->FindComponentByClass<UProjectileMovementComponent>())
                        {
                            FVector FireDirection = (PlayerPawn->GetActorLocation() - SpawnedProjectile->GetActorLocation()).GetSafeNormal();

                            // 여기에 "위쪽 방향"을 조금 섞어서 위로 뜨게 함 (Z값 추가)
                            FireDirection.Z += 0.5f; // 이 수치를 조절하면서 얼마나 위로 뜰지 조정 가능
                            FireDirection = FireDirection.GetSafeNormal();

                            // 분리 및 방향 설정
                            SpawnedProjectile->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
                            SpawnedProjectile->SetActorRotation(FireDirection.Rotation());

                            FVector ToTarget = PlayerPawn->GetActorLocation() - SpawnedProjectile->GetActorLocation();
                            float Distance = ToTarget.Size();

                            // 거리 기반 속도 조절
                            float MinSpeed = 600.f;
                            float MaxSpeed = 4000.f;
                            float MaxDistance = 2000.f;

                            float AdjustedSpeed = FMath::GetMappedRangeValueClamped(
                                FVector2D(0.f, MaxDistance),
                                FVector2D(MinSpeed, MaxSpeed),
                                Distance
                            );

                            // 회전도 맞춰주기
                            SpawnedProjectile->SetActorRotation(FireDirection.Rotation());

                            // 적용
                            Movement->Velocity = FireDirection * AdjustedSpeed;
                            Movement->ProjectileGravityScale = 1.0f; // 중력 크게
                            Movement->bShouldBounce = false;
                            Movement->Activate();
                        }
                    }
                }

                break;
            }
        }
        
    }
}
