// Fill out your copyright notice in the Description page of Project Settings.


#include "Projectiles/ProjectileBase.h"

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
#include <Character/MultiPlayerGameCharacter.h>
#include <Net/UnrealNetwork.h>

AProjectileBase::AProjectileBase()
{
	PrimaryActorTick.bCanEverTick = false;

	bReplicates = true;
	SetReplicateMovement(true);

	ProjectileMesh = CreateDefaultSubobject<UStaticMeshComponent>("ProjectileMesh");
	SetRootComponent(ProjectileMesh);
	ProjectileMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	ProjectileMesh->SetCollisionObjectType(ECC_WorldDynamic);
	ProjectileMesh->SetCollisionResponseToAllChannels(ECR_Ignore);
	ProjectileMesh->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
	ProjectileMesh->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Block);
	ProjectileMesh->SetNotifyRigidBodyCollision(true); // ← 이거 필수!
	ProjectileMesh->SetSimulatePhysics(false); // ← 충돌 이벤트만 받고 싶을 땐 꺼야 함
	ProjectileMesh->SetIsReplicated(true);
	ProjectileMesh->SetVisibility(true, true);

	ProjectileMovementComponent = CreateDefaultSubobject<UProjectileMovementComponent>("MovementComponent");

	OverlapSphere = CreateDefaultSubobject<USphereComponent>(TEXT("OverlapSphere"));
	// OverlapSphere 충돌 설정
	OverlapSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	OverlapSphere->SetCollisionObjectType(ECC_WorldDynamic); // ← 꼭 바꿔보기
	OverlapSphere->SetCollisionResponseToAllChannels(ECR_Ignore);
	OverlapSphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	OverlapSphere->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Overlap);
	OverlapSphere->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Overlap);

	OverlapSphere->SetGenerateOverlapEvents(true); // 꼭 있어야 이벤트가 발생함!
	OverlapSphere->SetupAttachment(GetRootComponent());

	NetCullDistanceSquared = 100000000.f;

}

void AProjectileBase::SetProjectileParams(const FProjectileParams& Params)
{
	if (IsValid(ProjectileMesh))
	{
		ProjectileMesh->SetStaticMesh(Params.ProjectileMesh);
	}

	if (IsValid(ProjectileMovementComponent))
	{
		ProjectileMovementComponent->InitialSpeed = Params.InitialSpeed;
		ProjectileMovementComponent->ProjectileGravityScale = Params.GravityScale;
		ProjectileMovementComponent->bShouldBounce = Params.bShouldBounce;
		ProjectileMovementComponent->Bounciness = Params.Bounciness;
	}
}

void AProjectileBase::BeginPlay()
{
	Super::BeginPlay();

	if (HasAuthority())
	{
		OverlapSphere->OnComponentBeginOverlap.AddDynamic(this, &AProjectileBase::OnSphereBeginOverlap);
		ProjectileMesh->OnComponentHit.AddDynamic(this, &AProjectileBase::OnProjectileHit);
	}
}

void AProjectileBase::OnSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, 
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!HasAuthority()) return;

	AMultiPlayerGameCharacter* OwnerCharacter = Cast<AMultiPlayerGameCharacter>(GetOwner());

	if (!OwnerCharacter) return;

	// 플레이어나 플레이어가 소유한 액터면 무시
	if (OtherActor == OwnerCharacter || OtherActor->GetOwner() == OwnerCharacter)
		return;

	AMultiPlayerGameCharacter* TeamCharacter = Cast<AMultiPlayerGameCharacter>(OtherActor);
	if (TeamCharacter) return;

	if (UAbilitySystemComponent* TargetASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(OtherActor))
	{
		DamageEffectInfo.TargetASC = TargetASC;
		URPGAbilitySystemLibrary::ApplyDamageEffect(DamageEffectInfo);

		//넉백 처리
		FVector KnockbackDirection = OtherActor->GetActorLocation() - GetActorLocation();
		KnockbackDirection.Normalize();
		float KnockbackStrength = 100.0f; // 넉백 세기 조절 가능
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
	}

	// 이펙트 처리
	Multicast_SpawnImpactEffect(GetActorLocation(), GetActorRotation());

	SetLifeSpan(0.3f);
}

void AProjectileBase::OnProjectileHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if(!HasAuthority()) return; // 서버에서만 실행

	AMultiPlayerGameCharacter* OwnerCharacter = Cast<AMultiPlayerGameCharacter>(GetOwner());
	if (!OwnerCharacter) return;

	if (OtherActor == OwnerCharacter || OtherActor->GetOwner() == OwnerCharacter) return;

	if (OtherActor && OtherActor != this)
	{
		Multicast_SpawnImpactEffect(GetActorLocation(), GetActorRotation());
		SetLifeSpan(1.f);
	}
}

void AProjectileBase::OnNiagaraFinished(UNiagaraComponent* PSystem)
{
	if (PSystem)
	{
		PSystem->DestroyComponent();
	}
}

void AProjectileBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	// 필요한 변수들 복제
	DOREPLIFETIME(AProjectileBase, DamageEffectInfo);
}

void AProjectileBase::Multicast_SpawnImpactEffect_Implementation(FVector Location, FRotator Rotation)
{
	if (ImpactEffect)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(
			GetWorld(),
			ImpactEffect,
			Location,
			Rotation,
			FVector(1.0f),
			true,
			true,
			ENCPoolMethod::AutoRelease
		);
	}
}


