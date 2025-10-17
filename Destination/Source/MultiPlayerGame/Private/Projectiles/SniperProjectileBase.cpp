// Fill out your copyright notice in the Description page of Project Settings.


#include "Projectiles/SniperProjectileBase.h"

#include "AbilitySystem/RPGAbilityTypes.h"
#include "Components/SphereComponent.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "Libraries/RPGAbilitySystemLibrary.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "NiagaraSystem.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "AbilitySystemInterface.h"
#include <Character/MultiPlayerGameCharacter.h>
#include <HitActor/HitActorBase.h>

ASniperProjectileBase::ASniperProjectileBase()
{

}

void ASniperProjectileBase::BeginPlay()
{
	Super::BeginPlay();
}

void ASniperProjectileBase::OnSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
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

		FVector KnockbackDirection = OtherActor->GetActorLocation() - GetActorLocation();
		KnockbackDirection.Normalize();
		float KnockbackStrength = 1500.0f;
		FVector KnockbackVelocity = KnockbackDirection * KnockbackStrength * OwnerCharacter->ImpulseForce;

		if (ACharacter* TargetCharacter = Cast<ACharacter>(OtherActor))
		{
			if (UCharacterMovementComponent* MoveComp = TargetCharacter->GetCharacterMovement())
			{
				MoveComp->Velocity = KnockbackVelocity;
			}
		}
		else if (OtherComp && OtherComp->IsSimulatingPhysics())
		{
			OtherComp->AddImpulse(KnockbackVelocity * 50.f, NAME_None, true);
		}

		// 데미지 추가 로직은 서버에서만 처리
		if (OwnerCharacter->GetSniper() >= 1)
		{
			DamageEffectInfo.BaseDamage += 7;
			URPGAbilitySystemLibrary::ApplyDamageEffect(DamageEffectInfo);
		}

		// 이펙트 스폰은 멀티캐스트 함수로 위임
		if (ImpactEffect)
		{
			Multicast_SniperSpawnImpactEffect(GetActorLocation(), GetActorRotation());
		}
	}
}

void ASniperProjectileBase::OnProjectileHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	AMultiPlayerGameCharacter* OwnerCharacter = Cast<AMultiPlayerGameCharacter>(GetOwner());

	if (OtherActor == OwnerCharacter || OtherActor->GetOwner() == OwnerCharacter)
		return;

	if (OtherActor && OtherActor != this)
	{
		if (ImpactEffect)
		{
			Multicast_SniperSpawnImpactEffect(GetActorLocation(), GetActorRotation());
		}

		SetLifeSpan(0.3f);
	}
}

void ASniperProjectileBase::Multicast_SniperSpawnImpactEffect_Implementation(const FVector& ImpactLocation, const FRotator& ImpactRotation)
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
		if (NiagaraComp && OwnerCharacter && OwnerCharacter->GetSniper() >= 1)
		{
			NiagaraComp->SetNiagaraVariableFloat(TEXT("User.Scale"), 10.0f);
			NiagaraComp->Activate(true);
		}
	}
}
