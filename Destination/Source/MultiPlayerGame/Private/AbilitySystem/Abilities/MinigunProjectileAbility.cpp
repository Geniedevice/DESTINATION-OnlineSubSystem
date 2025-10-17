// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/MinigunProjectileAbility.h"

#include "Projectiles/ProjectileBase.h"
#include "Data/ProjectileInfo.h"
#include "Interfaces/RPGAbilitySystemInterface.h"
#include "AbilitySystem/Abilities/RPGDamageAbility.h"
#include "Libraries/RPGAbilitySystemLibrary.h"
#include "Character/CharacterBase.h"
#include "EnhancedInputComponent.h"
#include "AbilitySystem/RPGAbilitySystemComponent.h"

UMinigunProjectileAbility::UMinigunProjectileAbility()
{
    InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;

    ProjectileDelay = 0.2f;
}

void UMinigunProjectileAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
    Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

    // 여기서 소화
    if (URPGAbilitySystemComponent* ASC = Cast<URPGAbilitySystemComponent>(ActorInfo->AbilitySystemComponent.Get()))
    {
        if (ASC->QueuedInputPressedHandles.Contains(Handle))
        {
            ASC->QueuedInputPressedHandles.Remove(Handle);
            OnInputPressed();
        }
    }

}

void UMinigunProjectileAbility::OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec)
{
    Super::OnGiveAbility(ActorInfo, Spec);

    AvatarActorFromInfo = GetAvatarActorFromActorInfo();

    if (!ProjectileToSpawnTag.IsValid() || !IsValid(AvatarActorFromInfo)) return;

    if (UProjectileInfo* ProjectileInfo = URPGAbilitySystemLibrary::GetProjectileInfo(AvatarActorFromInfo))
    {
        CurrentProjectileParams = *ProjectileInfo->ProjectileInfoMap.Find(ProjectileToSpawnTag);
    }
}

void UMinigunProjectileAbility::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
    GetWorld()->GetTimerManager().ClearTimer(ProjectileTimerHandle);
    Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UMinigunProjectileAbility::InputPressed(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo)
{
    Super::InputPressed(Handle, ActorInfo, ActivationInfo);

    // 무조건 발사 시도
    OnInputPressed();
}

void UMinigunProjectileAbility::InputReleased(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo)
{
    if (IsActive())
    {
        OnInputReleased();
    }
    else
    {
        Super::InputReleased(Handle, ActorInfo, ActivationInfo);
    }
}

void UMinigunProjectileAbility::SpawnProjectile()
{
    if (!IsValid(CurrentProjectileParams.ProjectileClass))
        return;


    ACharacter* Character = Cast<ACharacter>(AvatarActorFromInfo);
    if (!Character) return;

    USkeletalMeshComponent* SkeletalMesh = Character->GetMesh();
    if (!SkeletalMesh) return;

    // 소켓의 전체 Transform 가져오기 (위치 + 회전)
    const FTransform SocketTransform = SkeletalMesh->GetSocketTransform(TEXT("minigun_socket_hand_r"), RTS_World);

    FVector SocketLocation = SocketTransform.GetLocation();
    FRotator SocketRotation = SocketTransform.Rotator();

    // 무기 방향을 반영하여 발사 방향 계산 (소켓의 ForwardVector 사용)
    const FVector ForwardVector = -SocketTransform.GetUnitAxis(EAxis::X);

    const FVector TargetLocation = SocketLocation + (ForwardVector * 10000);  // 10m 앞으로 발사
    const FRotator TargetRotation = ForwardVector.Rotation();  // 소켓의 방향을 그대로 반영

    // 스폰 Transform 설정
    FTransform SpawnTransform;
    SpawnTransform.SetLocation(SocketLocation);
    SpawnTransform.SetRotation(TargetRotation.Quaternion());

    // 총알 스폰
    if (AProjectileBase* SpawnProjectile = GetWorld()->SpawnActorDeferred<AProjectileBase>(CurrentProjectileParams.ProjectileClass, SpawnTransform, AvatarActorFromInfo))
    {
        SpawnProjectile->SetProjectileParams(CurrentProjectileParams);

        FDamageEffectInfo DamageEffectInfo;
        CaptureDamageEffectInfo(nullptr, DamageEffectInfo);

        SpawnProjectile->DamageEffectInfo = DamageEffectInfo;

        SpawnProjectile->FinishSpawning(SpawnTransform);
    }


}

void UMinigunProjectileAbility::OnInputPressed()
{
    //// 첫 발사
    //SpawnProjectile();

    //// 타이머 설정 (ProjectileDelay 간격으로 FireProjectileTimerCallback 호출)
    //GetWorld()->GetTimerManager().SetTimer(
    //    ProjectileTimerHandle,
    //    this,
    //    &UMinigunProjectileAbility::FireProjectileTimerCallback,
    //    ProjectileDelay,
    //    true);
}

void UMinigunProjectileAbility::OnInputReleased()
{
    // 타이머 정지
    GetWorld()->GetTimerManager().ClearTimer(ProjectileTimerHandle);

    // 어빌리티 종료
    EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UMinigunProjectileAbility::FireProjectileTimerCallback()
{
    if (!AvatarActorFromInfo->HasAuthority())
        return;

    //첫 발사
    SpawnProjectile();

    // 타이머 설정 (ProjectileDelay 간격으로 FireProjectileTimerCallback 호출)
    GetWorld()->GetTimerManager().SetTimer(
        ProjectileTimerHandle,
        this,
        &UMinigunProjectileAbility::FireProjectileTimerCallback,
        ProjectileDelay,
        true);
}