// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/ZombieProjectileAbility.h"

#include "Projectiles/ProjectileBase.h"
#include "Data/ProjectileInfo.h"
#include "Interfaces/RPGAbilitySystemInterface.h"
#include "AbilitySystem/Abilities/RPGDamageAbility.h"
#include "Libraries/RPGAbilitySystemLibrary.h"
#include "HitActor/HitActorBase.h"
#include "Character/CharacterBase.h"

UZombieProjectileAbility::UZombieProjectileAbility()
{
    InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

void UZombieProjectileAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
    Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
}

void UZombieProjectileAbility::OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec)
{
	Super::OnGiveAbility(ActorInfo, Spec);

    AvatarActorFromInfo = GetAvatarActorFromActorInfo();

    if (!IsValid(AvatarActorFromInfo)) return;
}

void UZombieProjectileAbility::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);

	SpawnedProjectile->OnDeactivated();
}

void UZombieProjectileAbility::DeactiveProjectile()
{
	if (SpawnedProjectile)
	{
		SpawnedProjectile->OnDeactivated();
	}
}

void UZombieProjectileAbility::SpawnProjectile()
{
	if (!AvatarActorFromInfo) return;

	ACharacter* Character = Cast<ACharacter>(AvatarActorFromInfo);
	if (!Character) return;

	USkeletalMeshComponent* SkeletalMesh = Character->GetMesh();
	if (!SkeletalMesh) return;

	const FName LeftSocket = TEXT("Socket_LeftHand");
	const FName RightSocket = TEXT("Socket_RightHand");
	const FTransform LeftSocketTransform = SkeletalMesh->GetSocketTransform(LeftSocket, RTS_World);
	const FTransform RightSocketTransform = SkeletalMesh->GetSocketTransform(RightSocket, RTS_World);

	FVector LeftSocketLocation = LeftSocketTransform.GetLocation();
	FRotator LeftSocketRotation = (-LeftSocketTransform.GetUnitAxis(EAxis::X)).Rotation();
	FTransform LeftSpawnTransform(LeftSocketRotation, LeftSocketLocation);

	FVector RightSocketLocation = RightSocketTransform.GetLocation();
	FRotator RightSocketRotation = (-RightSocketTransform.GetUnitAxis(EAxis::X)).Rotation();
	FTransform RightSpawnTransform(RightSocketRotation, RightSocketLocation);

	// 이미 존재하면 재활용
	if (IsValid(SpawnedProjectile))
	{
		SpawnedProjectile->SetActorLocation(LeftSocketLocation);
		SpawnedProjectile->SetActorRotation(LeftSocketRotation);
		SpawnedProjectile->SetActorEnableCollision(true);
		SpawnedProjectile->SetActorHiddenInGame(false);
		SpawnedProjectile->AttachToComponent(SkeletalMesh, FAttachmentTransformRules::SnapToTargetNotIncludingScale, LeftSocket);
	}
	else
	{
		// 새로 생성
		AHitActorBase* NewProjectile = GetWorld()->SpawnActorDeferred<AHitActorBase>(HitBoxClass, LeftSpawnTransform, AvatarActorFromInfo);
		if (!NewProjectile) return;

		FDamageEffectInfo DamageEffectInfo;
		CaptureDamageEffectInfo(nullptr, DamageEffectInfo);
		NewProjectile->DamageEffectInfo = DamageEffectInfo;

		NewProjectile->FinishSpawning(LeftSpawnTransform);
		NewProjectile->AttachToComponent(SkeletalMesh, FAttachmentTransformRules::SnapToTargetNotIncludingScale, LeftSocket);
		NewProjectile->SetActorEnableCollision(true);
		NewProjectile->SetActorHiddenInGame(false);
		NewProjectile->SetOwner(AvatarActorFromInfo);

		SpawnedProjectile = NewProjectile; // 저장
	}

	SpawnedProjectile->OnActivated();
}
