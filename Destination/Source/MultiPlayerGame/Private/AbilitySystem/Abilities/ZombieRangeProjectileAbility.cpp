// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/ZombieRangeProjectileAbility.h"

#include "Projectiles/ProjectileBase.h"
#include "Data/ProjectileInfo.h"
#include "Interfaces/RPGAbilitySystemInterface.h"
#include "AbilitySystem/Abilities/RPGDamageAbility.h"
#include "Libraries/RPGAbilitySystemLibrary.h"
#include "HitActor/HitActorBase.h"
#include "Character/CharacterBase.h"
#include <HitActor/RangeHitActorBase.h>

UZombieRangeProjectileAbility::UZombieRangeProjectileAbility()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}


void UZombieRangeProjectileAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
}

void UZombieRangeProjectileAbility::OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec)
{
	Super::OnGiveAbility(ActorInfo, Spec);

	AvatarActorFromInfo = GetAvatarActorFromActorInfo();

	if (!IsValid(AvatarActorFromInfo)) return;
}

void UZombieRangeProjectileAbility::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UZombieRangeProjectileAbility::SpawnProjectile()
{
    ACharacter* Character = Cast<ACharacter>(AvatarActorFromInfo);
    if (!Character || !AvatarActorFromInfo) return;

    USkeletalMeshComponent* SkeletalMesh = Character->GetMesh();
    if (!SkeletalMesh) return;

    const FName SocketName = TEXT("Socket_LeftHand");

    // ─────────────────────────────────────
    // 재사용
    if (SpawnedProjectile && IsValid(SpawnedProjectile))
    {
        // 부착 위치 기준으로 트랜스폼 설정
        SpawnedProjectile->SetActorTransform(FTransform::Identity);
        SpawnedProjectile->SetActorScale3D(FVector(1.0f)); // 혹시 스케일이 0일 경우 대비

        SpawnedProjectile->AttachToComponent(SkeletalMesh, FAttachmentTransformRules::SnapToTargetNotIncludingScale, SocketName);

        // 보이기 관련 설정
        SpawnedProjectile->SetActorHiddenInGame(false);
        SpawnedProjectile->SetActorEnableCollision(true);
        SpawnedProjectile->SetActorTickEnabled(true);

        // 사용자 정의 초기화
        SpawnedProjectile->OnActivated();

        return;
    }

    // ─────────────────────────────────────
    // 새로 생성
    // 초기 위치는 AttachToComponent가 대체하므로 더미 트랜스폼 사용
    FTransform DummyTransform;
    DummyTransform.SetLocation(FVector::ZeroVector);
    DummyTransform.SetRotation(FQuat::Identity);

    SpawnedProjectile = GetWorld()->SpawnActorDeferred<ARangeHitActorBase>(HitBoxClass, DummyTransform, AvatarActorFromInfo);
    if (SpawnedProjectile)
    {
        // 데미지 정보 전달
        FDamageEffectInfo DamageEffectInfo;
        CaptureDamageEffectInfo(nullptr, DamageEffectInfo);
        SpawnedProjectile->DamageEffectInfo = DamageEffectInfo;

        // 스폰 완료
        SpawnedProjectile->FinishSpawning(DummyTransform);

        // 부착 (FinishSpawning 후에)
        SpawnedProjectile->AttachToComponent(SkeletalMesh, FAttachmentTransformRules::SnapToTargetNotIncludingScale, SocketName);

        // 보이기 및 설정
        SpawnedProjectile->SetOwner(AvatarActorFromInfo);

        // 사용자 정의 초기화
        SpawnedProjectile->OnActivated();
    }
}
