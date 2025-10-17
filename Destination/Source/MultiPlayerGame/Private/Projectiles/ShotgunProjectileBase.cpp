// Fill out your copyright notice in the Description page of Project Settings.


#include "Projectiles/ShotgunProjectileBase.h"

#include "AbilitySystem/RPGAbilityTypes.h"
#include "Components/SphereComponent.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "Libraries/RPGAbilitySystemLibrary.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "GameFramework/Character.h"
#include "NiagaraSystem.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "AbilitySystemInterface.h"
#include <Character/MultiPlayerGameCharacter.h>
#include <Character/EnemyBase.h>

AShotgunProjectileBase::AShotgunProjectileBase()
{
}

void AShotgunProjectileBase::BeginPlay()
{
	Super::BeginPlay();
}

void AShotgunProjectileBase::OnSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!HasAuthority()) return;

	if (OtherActor == GetOwner())
		return;

	AMultiPlayerGameCharacter* OwnerCharacter = Cast<AMultiPlayerGameCharacter>(GetOwner());

	AMultiPlayerGameCharacter* TeamCharacter = Cast<AMultiPlayerGameCharacter>(OtherActor);
	if (TeamCharacter) return;

	if (UAbilitySystemComponent* TargetASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(OtherActor))
	{
		DamageEffectInfo.TargetASC = TargetASC;
		URPGAbilitySystemLibrary::ApplyDamageEffect(DamageEffectInfo);

		//넉백 처리
		FVector KnockbackDirection = OtherActor->GetActorLocation() - GetActorLocation();
		KnockbackDirection.Normalize();
		float KnockbackStrength = 150.0f; // 넉백 세기 조절 가능
		FVector KnockbackVelocity = KnockbackDirection * KnockbackStrength * OwnerCharacter->ImpulseForce;

		// Character일 경우 LaunchCharacter 사용
		if (ACharacter* TargetCharacter = Cast<ACharacter>(OtherActor))
		{
			TargetCharacter->LaunchCharacter(KnockbackVelocity, true, true);
		}
		// 그 외에는 물리 시뮬레이션이 가능한 컴포넌트에 힘을 가함
		else if (OtherComp && OtherComp->IsSimulatingPhysics())
		{
			OtherComp->AddImpulse(KnockbackVelocity, NAME_None, true);
		}

		// ?? 이펙트 소환
		if (ImpactEffect)
		{
			Multicast_ShotgunSpawnImpactEffect(GetActorLocation(), GetActorRotation());
		}

	}
	// 총알은 바로 삭제
	SetLifeSpan(0.3f);
}

void AShotgunProjectileBase::OnProjectileHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	AMultiPlayerGameCharacter* OwnerCharacter = Cast<AMultiPlayerGameCharacter>(GetOwner());

	if (OtherActor == OwnerCharacter || OtherActor->GetOwner() == OwnerCharacter)
		return;

	if (OtherActor && OtherActor != this)
	{
		if (ImpactEffect)
		{
			Multicast_ShotgunSpawnImpactEffect(GetActorLocation(), GetActorRotation());
		}

		// 도탄 조건: 몇 번까지 튕길 수 있는지 제한
		if (RemainingRicochetCount > 0 && OwnerCharacter->GetShotgun() >= 2)
		{
			RemainingRicochetCount--;

			// 반사 방향 계산
			FVector IncomingDirection = GetVelocity().GetSafeNormal();
			FVector ReflectedDirection = FMath::GetReflectionVector(IncomingDirection, Hit.Normal);

			// 새로운 방향 설정
			ProjectileMovementComponent->Velocity = ReflectedDirection * ProjectileMovementComponent->InitialSpeed;

			// 위치 약간 앞으로 이동해서 붙는 문제 방지
			SetActorLocation(Hit.ImpactPoint + ReflectedDirection * 10.f);
		}
		else
		{
			Destroy(); // 마지막 튕김 이후 파괴
		}

	}
}

void AShotgunProjectileBase::Multicast_ShotgunSpawnImpactEffect_Implementation(const FVector& ImpactLocation, const FRotator& ImpactRotation)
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

		// 중요: 나이아가라 변수 설정도 멀티캐스트 함수 안에서 해야 모든 클라이언트에게 적용됩니다.
		AMultiPlayerGameCharacter* OwnerCharacter = Cast<AMultiPlayerGameCharacter>(GetOwner());

		if (NiagaraComp && OwnerCharacter->GetShotgun() >= 1)
		{
			NiagaraComp->SetNiagaraVariableFloat(TEXT("User.Scale"), 4.0f);
			NiagaraComp->Activate(true);

			// 충돌한 위치 기준으로 일정 반경 내의 적 검색
			float DamageRadius = 800.0f; // 원하는 범위 설정
			TArray<AActor*> HitActors;
			UGameplayStatics::GetAllActorsWithInterface(GetWorld(), UAbilitySystemInterface::StaticClass(), HitActors);

			for (AActor* HitActor : HitActors)
			{
				// AEnemyBase 타입인지 먼저 확인
				if (AEnemyBase* Enemy = Cast<AEnemyBase>(HitActor))
				{
					// 자기 자신이 아니고, 범위 내에 있을 때
					if (Enemy != GetOwner() && FVector::Dist(GetActorLocation(), Enemy->GetActorLocation()) <= DamageRadius)
					{
						DamageEffectInfo.BaseDamage += 2;
						URPGAbilitySystemLibrary::ApplyDamageEffect(DamageEffectInfo);
					}
				}
			}
		}
	}
}