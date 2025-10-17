// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/ZombieBossProjectileAbility.h"

#include "Projectiles/ProjectileBase.h"
#include "Data/ProjectileInfo.h"
#include "Interfaces/RPGAbilitySystemInterface.h"
#include "AbilitySystem/Abilities/RPGDamageAbility.h"
#include "Libraries/RPGAbilitySystemLibrary.h"
#include "HitActor/HitActorBase.h"
#include "Components/BoxComponent.h"
#include "Character/CharacterBase.h"

UZombieBossProjectileAbility::UZombieBossProjectileAbility()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

void UZombieBossProjectileAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
}

void UZombieBossProjectileAbility::OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec)
{
	Super::OnGiveAbility(ActorInfo, Spec);

	AvatarActorFromInfo = GetAvatarActorFromActorInfo();

	if (!IsValid(AvatarActorFromInfo)) return;
}

void UZombieBossProjectileAbility::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);

}

void UZombieBossProjectileAbility::DeactiveProjectile()
{
	if (SpawnedLeftProjectile && SpawnedRightProjectile)
	{
		SpawnedLeftProjectile->OnDeactivated();
		SpawnedRightProjectile->OnDeactivated();
	}
}

void UZombieBossProjectileAbility::SpawnProjectile()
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
	if (IsValid(SpawnedLeftProjectile))
	{
		SpawnedLeftProjectile->SetActorLocation(LeftSocketLocation);
		SpawnedLeftProjectile->SetActorRotation(LeftSocketRotation);
		SpawnedLeftProjectile->SetActorEnableCollision(true);
		SpawnedLeftProjectile->SetActorHiddenInGame(false);
		SpawnedLeftProjectile->AttachToComponent(SkeletalMesh, FAttachmentTransformRules::SnapToTargetNotIncludingScale, LeftSocket);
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

		SpawnedLeftProjectile = NewProjectile; // 저장
	}

	// 이미 존재하면 재활용
	if (IsValid(SpawnedRightProjectile))
	{
		SpawnedRightProjectile->SetActorLocation(RightSocketLocation);
		SpawnedRightProjectile->SetActorRotation(RightSocketRotation);
		SpawnedRightProjectile->SetActorEnableCollision(true);
		SpawnedRightProjectile->SetActorHiddenInGame(false);
		SpawnedRightProjectile->AttachToComponent(SkeletalMesh, FAttachmentTransformRules::SnapToTargetNotIncludingScale, RightSocket);
	}
	else
	{
		// 새로 생성
		AHitActorBase* NewProjectile = GetWorld()->SpawnActorDeferred<AHitActorBase>(HitBoxClass, RightSpawnTransform, AvatarActorFromInfo);
		if (!NewProjectile) return;

		FDamageEffectInfo DamageEffectInfo;
		CaptureDamageEffectInfo(nullptr, DamageEffectInfo);
		NewProjectile->DamageEffectInfo = DamageEffectInfo;

		NewProjectile->FinishSpawning(RightSpawnTransform);
		NewProjectile->AttachToComponent(SkeletalMesh, FAttachmentTransformRules::SnapToTargetNotIncludingScale, RightSocket);
		NewProjectile->SetActorEnableCollision(true);
		NewProjectile->SetActorHiddenInGame(false);
		NewProjectile->SetOwner(AvatarActorFromInfo);

		SpawnedRightProjectile = NewProjectile; // 저장
	}

	SpawnedLeftProjectile->CollisionBox->SetBoxExtent(FVector(150.f));
	SpawnedLeftProjectile->OnActivated();

	SpawnedRightProjectile->CollisionBox->SetBoxExtent(FVector(150.f));
	SpawnedRightProjectile->OnActivated();
}