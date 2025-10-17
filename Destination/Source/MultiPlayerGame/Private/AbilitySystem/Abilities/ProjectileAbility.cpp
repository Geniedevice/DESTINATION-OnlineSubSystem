// Fill out your copyright notice in the Description page of Project Settings.

#include "AbilitySystem/Abilities/ProjectileAbility.h"

#include "Projectiles/ProjectileBase.h"
#include "Data/ProjectileInfo.h"
#include "Interfaces/RPGAbilitySystemInterface.h"
#include "AbilitySystem/Abilities/RPGDamageAbility.h"
#include "Libraries/RPGAbilitySystemLibrary.h"
#include "Character/CharacterBase.h"
#include "EnhancedInputComponent.h"
#include "AbilitySystem/RPGAbilitySystemComponent.h"
#include <Net/UnrealNetwork.h>
#include <Game/PlayerState/RPGPlayerState.h>

UProjectileAbility::UProjectileAbility()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;

    ProjectileDelay = 0.1f;
}

void UProjectileAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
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

void UProjectileAbility::OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec)
{
	Super::OnGiveAbility(ActorInfo, Spec);

	AvatarActorFromInfo = GetAvatarActorFromActorInfo();

	if (!ProjectileToSpawnTag.IsValid() || !IsValid(AvatarActorFromInfo)) return;

    if (UProjectileInfo* ProjectileInfo = URPGAbilitySystemLibrary::GetProjectileInfo(AvatarActorFromInfo))
    {
        CurrentProjectileParams = *ProjectileInfo->ProjectileInfoMap.Find(ProjectileToSpawnTag);
    }

}

void UProjectileAbility::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
    if (GetWorld())
    {
        GetWorld()->GetTimerManager().ClearTimer(ProjectileTimerHandle);
    }

    Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UProjectileAbility::InputPressed(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo)
{
    Super::InputPressed(Handle, ActorInfo, ActivationInfo);

    // 클라이언트에서 서버 호출
    if (!AvatarActorFromInfo->HasAuthority())
    {
        Server_StartFiring();
    }
    else
    {
        OnInputPressed();
    }
}

void UProjectileAbility::InputReleased(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo)
{
    if (IsActive())
    {
        if (!AvatarActorFromInfo->HasAuthority())
        {
            Server_StopFiring();
        }
        else
        {
            OnInputReleased();
        }
    }
    else
    {
        Super::InputReleased(Handle, ActorInfo, ActivationInfo);
    }
}

void UProjectileAbility::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(UProjectileAbility, ProjectileToSpawnTag); 
    DOREPLIFETIME(UProjectileAbility, CurrentProjectileParams);
    DOREPLIFETIME(UProjectileAbility, ProjectileDelay);
}

void UProjectileAbility::SpawnProjectile()
{
    if (!IsValid(CurrentProjectileParams.ProjectileClass))
        return;

    UE_LOG(LogTemp, Warning, TEXT("AvatarActorFromInfo: %s"), *GetNameSafe(AvatarActorFromInfo));
    UE_LOG(LogTemp, Warning, TEXT("HasAuthority: %d"), GetAvatarActorFromActorInfo()->HasAuthority());

    AActor* AvatarActor = GetAvatarActorFromActorInfo();
    if (!AvatarActor) return;

    ACharacter* Character = Cast<ACharacter>(AvatarActorFromInfo);
    if (!Character) return;

    USkeletalMeshComponent* SkeletalMesh = Character->GetMesh();
    if (!SkeletalMesh) return;

     // 소켓 Transform 가져오기
     const FTransform SocketTransform = SkeletalMesh->GetSocketTransform(TEXT("rifle_socket_hand_r"), RTS_World);

     FVector SocketLocation = SocketTransform.GetLocation();
     FRotator SocketRotation = SocketTransform.Rotator();

     // 발사 방향 계산
     const FVector ForwardVector = -SocketTransform.GetUnitAxis(EAxis::X);
     const FRotator TargetRotation = ForwardVector.Rotation();

     // 최종 스폰 Transform
     FTransform SpawnTransform;
     SpawnTransform.SetLocation(SocketLocation);
     SpawnTransform.SetRotation(TargetRotation.Quaternion());

     // 총알 스폰
     if (AProjectileBase* SpawnProjectile = GetWorld()->SpawnActorDeferred<AProjectileBase>(
         CurrentProjectileParams.ProjectileClass,
         SpawnTransform,
         Character,        // Owner
         Character,      // Instigator는 발사자
         ESpawnActorCollisionHandlingMethod::AlwaysSpawn))
     {
         SpawnProjectile->SetProjectileParams(CurrentProjectileParams);

         FDamageEffectInfo DamageEffectInfo;
         CaptureDamageEffectInfo(nullptr, DamageEffectInfo);

         SpawnProjectile->DamageEffectInfo = DamageEffectInfo;

         SpawnProjectile->FinishSpawning(SpawnTransform);
     }

    

}

void UProjectileAbility::Server_SpawnProjectile_Implementation()
{
    UE_LOG(LogTemp, Warning, TEXT("Server spawned projectile"));
    SpawnProjectile(); // 서버에서 다시 실행 → 실제 스폰
}


void UProjectileAbility::OnInputPressed()
{
    //if (!GetAvatarActorFromActorInfo()->HasAuthority())
    //{
    //    Server_StartFiring();
    //    return;
    //}

    //// 서버 권한이면 바로 스폰 시작
    //SpawnProjectile(); // SpawnProjectile()로 서버 총알 스폰

    //GetWorld()->GetTimerManager().SetTimer(
    //    ProjectileTimerHandle,
    //    this,
    //    &UProjectileAbility::FireProjectileTimerCallback,
    //    ProjectileDelay,
    //    true);
}

void UProjectileAbility::OnInputReleased()
{
    if (!GetAvatarActorFromActorInfo()->HasAuthority())
    {
        Server_StopFiring();
        return;
    }

    GetWorld()->GetTimerManager().ClearTimer(ProjectileTimerHandle);
    EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UProjectileAbility::Server_StartFiring_Implementation()
{
    // 즉시 한 발 발사
    SpawnProjectile();

    // 서버에서만 타이머 설정
    GetWorld()->GetTimerManager().SetTimer(
        ProjectileTimerHandle,
        this,
        &UProjectileAbility::FireProjectileTimerCallback,
        ProjectileDelay,
        true);
}

void UProjectileAbility::Server_StopFiring_Implementation()
{
    GetWorld()->GetTimerManager().ClearTimer(ProjectileTimerHandle);

    EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UProjectileAbility::FireProjectileTimerCallback()
{
    if (!AvatarActorFromInfo->HasAuthority())
        return;

    if (!IsValid(this) || !IsActive())
    {
        GetWorld()->GetTimerManager().ClearTimer(ProjectileTimerHandle);
        return;
    }
    // 즉시 한 발 발사
    SpawnProjectile();

    // 서버에서만 타이머 설정
    GetWorld()->GetTimerManager().SetTimer(
        ProjectileTimerHandle,
        this,
        &UProjectileAbility::FireProjectileTimerCallback,
        ProjectileDelay,
        true);
}
