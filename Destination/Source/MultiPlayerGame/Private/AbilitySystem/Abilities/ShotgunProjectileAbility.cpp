// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/ShotgunProjectileAbility.h"

#include "Projectiles/ProjectileBase.h"
#include "Data/ProjectileInfo.h"
#include "Interfaces/RPGAbilitySystemInterface.h"
#include "AbilitySystem/Abilities/RPGDamageAbility.h"
#include "Libraries/RPGAbilitySystemLibrary.h"
#include "Character/CharacterBase.h"
#include <EnhancedInputComponent.h>
#include <AbilitySystem/RPGAbilitySystemComponent.h>

UShotgunProjectileAbility::UShotgunProjectileAbility()
{
    InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;

    ProjectileDelay = 0.5f;
}

void UShotgunProjectileAbility::SpawnProjectile()
{
    if (!IsValid(CurrentProjectileParams.ProjectileClass))
        return;

    ACharacter* Character = Cast<ACharacter>(AvatarActorFromInfo);
    if (!Character) return;

    USkeletalMeshComponent* SkeletalMesh = Character->GetMesh();
    if (!SkeletalMesh) return;

    // 소켓의 전체 Transform 가져오기 (위치 + 회전)
    const FTransform SocketTransform = SkeletalMesh->GetSocketTransform(TEXT("shotgun_socket_hand_r"), RTS_World);
    const FVector SocketLocation = SocketTransform.GetLocation();
    const FRotator SocketRotation = SocketTransform.Rotator();

    // 발사 설정
    const int32 NumberOfProjectiles = 5; // 발사할 탄환 수
    const float SpreadAngle = 15.0f; // 산탄 각도 (도 단위)
    const FVector ForwardVector = -SocketTransform.GetUnitAxis(EAxis::X); // 소켓의 전방 벡터

    for (int32 i = 0; i < NumberOfProjectiles; ++i)
    {
        // 산탄 각도 계산
        const float AngleOffset = SpreadAngle * (i - (NumberOfProjectiles - 1) / 2.0f);
        const FRotator ProjectileRotation = FRotator(0.0f, AngleOffset, 0.0f);
        const FVector AdjustedDirection = ProjectileRotation.RotateVector(ForwardVector);

        // 스폰 Transform 설정
        FTransform SpawnTransform = SocketTransform;
        SpawnTransform.SetRotation(AdjustedDirection.ToOrientationQuat());

        // 탄환 스폰
        if (AProjectileBase* SpawnedProjectile = GetWorld()->SpawnActorDeferred<AProjectileBase>(CurrentProjectileParams.ProjectileClass, SpawnTransform, AvatarActorFromInfo))
        {
            SpawnedProjectile->SetProjectileParams(CurrentProjectileParams);

            FDamageEffectInfo DamageEffectInfo;
            CaptureDamageEffectInfo(nullptr, DamageEffectInfo);

            SpawnedProjectile->DamageEffectInfo = DamageEffectInfo;

            SpawnedProjectile->FinishSpawning(SpawnTransform);
        }
    }
}

void UShotgunProjectileAbility::OnInputPressed()
{
    //// 첫 발사
    //SpawnProjectile();

    //// 타이머 설정 (ProjectileDelay 간격으로 FireProjectileTimerCallback 호출)
    //GetWorld()->GetTimerManager().SetTimer(
    //    ProjectileTimerHandle,
    //    this,
    //    &UShotgunProjectileAbility::FireProjectileTimerCallback,
    //    ProjectileDelay,
    //    true);
}

void UShotgunProjectileAbility::FireProjectileTimerCallback()
{
    if (!AvatarActorFromInfo->HasAuthority())
        return;

    //첫 발사
    SpawnProjectile();

    // 타이머 설정 (ProjectileDelay 간격으로 FireProjectileTimerCallback 호출)
    GetWorld()->GetTimerManager().SetTimer(
        ProjectileTimerHandle,
        this,
        &UShotgunProjectileAbility::FireProjectileTimerCallback,
        ProjectileDelay,
        true);
}

