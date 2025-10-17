// Fill out your copyright notice in the Description page of Project Settings.


#include "Projectiles/BazookaProjectileBase.h"

#include "AbilitySystem/RPGAbilityTypes.h"
#include "Components/SphereComponent.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "Libraries/RPGAbilitySystemLibrary.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "NiagaraSystem.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "AbilitySystemInterface.h"
#include "Character/EnemyBase.h"
#include <Character/MultiPlayerGameCharacter.h>

ABazookaProjectileBase::ABazookaProjectileBase()
{
}

void ABazookaProjectileBase::BeginPlay()
{
	Super::BeginPlay();
}

void ABazookaProjectileBase::OnSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!HasAuthority()) return;

	if (OtherActor == GetOwner())
		return;

	AMultiPlayerGameCharacter* OwnerCharacter = Cast<AMultiPlayerGameCharacter>(GetOwner());

	// 충돌한 위치 기준으로 일정 반경 내의 적 검색
	float DamageRadius = 800.0f; // 원하는 범위 설정
	TArray<AActor*> HitActors;
	UGameplayStatics::GetAllActorsWithInterface(GetWorld(), UAbilitySystemInterface::StaticClass(), HitActors);

	for (AActor* HitActor : HitActors)
	{
		AMultiPlayerGameCharacter* TeamCharacter = Cast<AMultiPlayerGameCharacter>(OtherActor);
		if (TeamCharacter) continue;

		// AEnemyBase 타입인지 먼저 확인
		if (AEnemyBase* Enemy = Cast<AEnemyBase>(HitActor))
		{
			// 자기 자신이 아니고, 범위 내에 있을 때
			if (Enemy != GetOwner() && FVector::Dist(GetActorLocation(), Enemy->GetActorLocation()) <= DamageRadius)
			{
				if (UAbilitySystemComponent* TargetASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(Enemy))
				{
					DamageEffectInfo.TargetASC = TargetASC;
					URPGAbilitySystemLibrary::ApplyDamageEffect(DamageEffectInfo);

					// 1. 넉백
					FVector KnockbackDir = Enemy->GetActorLocation() - GetActorLocation();
					KnockbackDir.Z += 0.5f;
					KnockbackDir.Normalize();
					FVector KnockbackVel = KnockbackDir * 800.0f * OwnerCharacter->ImpulseForce;;

					// 2. 캐릭터 밀기
					if (ACharacter* TargetChar = Cast<ACharacter>(Enemy))
					{
						if (auto* MoveComp = TargetChar->GetCharacterMovement())
						{
							MoveComp->Velocity = KnockbackVel;
						}
					}
				}
			}
		}
	}

	// 스케일 계산: 기본 크기 (1.0f) 기준으로 조정
	float ScaleFactor = DamageRadius / 100.f; // 100.0f 는 나이아가라 기본 크기 조절 기준

	// 이펙트 소환
	if (ImpactEffect)
	{
		Multicast_BazookaSpawnImpactEffect(GetActorLocation(), GetActorRotation());
	}
	// 총알은 바로 삭제
	SetLifeSpan(0.3f);
}

void ABazookaProjectileBase::OnProjectileHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	AMultiPlayerGameCharacter* OwnerCharacter = Cast<AMultiPlayerGameCharacter>(GetOwner());

	if (OtherActor == OwnerCharacter || OtherActor->GetOwner() == OwnerCharacter)
		return;

	if (OtherActor && OtherActor != this)
	{
		if (ImpactEffect)
		{
			Multicast_BazookaSpawnImpactEffect(GetActorLocation(), GetActorRotation());
		}

		SetLifeSpan(0.3f);
	}
}

void ABazookaProjectileBase::Multicast_BazookaSpawnImpactEffect_Implementation(const FVector& ImpactLocation, const FRotator& ImpactRotation)
{
	if (ImpactEffect)
	{
		UNiagaraComponent* NiagaraComp = UNiagaraFunctionLibrary::SpawnSystemAtLocation(
			GetWorld(),
			ImpactEffect,
			ImpactLocation,
			ImpactRotation,
			FVector(1.0f),
			false,
			true,
			ENCPoolMethod::AutoRelease
		);

	}
}