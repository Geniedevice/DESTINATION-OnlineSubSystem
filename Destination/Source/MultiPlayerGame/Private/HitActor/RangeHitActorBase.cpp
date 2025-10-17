// Fill out your copyright notice in the Description page of Project Settings.


#include "HitActor/RangeHitActorBase.h"

#include "Character/MultiPlayerGameCharacter.h"
#include "HitActor/HitActorBase.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Actor.h"
#include "AbilitySystem/RPGAbilityTypes.h"
#include "AbilitySystemGlobals.h"
#include "Libraries/RPGAbilitySystemLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "NiagaraFunctionLibrary.h"
#include <Character/EnemyBase.h>
#include "HitActor/HitActorBase.h"

ARangeHitActorBase::ARangeHitActorBase()
{
    PrimaryActorTick.bCanEverTick = false;
	RootComponent = ProjectileMesh;

    // 스태틱 메시 생성
	ProjectileMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	ProjectileMesh->SetCollisionObjectType(ECC_WorldDynamic);
	ProjectileMesh->SetCollisionResponseToAllChannels(ECR_Ignore);
	ProjectileMesh->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
	ProjectileMesh->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Block);
	ProjectileMesh->SetNotifyRigidBodyCollision(true);
	ProjectileMesh->SetSimulatePhysics(false); // 반드시 false

    // Projectile Movement 초기화
    ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
    ProjectileMovement->InitialSpeed = 1000.f;
    ProjectileMovement->MaxSpeed = 1000.f;
    ProjectileMovement->bRotationFollowsVelocity = true;
    ProjectileMovement->bShouldBounce = false;
    ProjectileMovement->ProjectileGravityScale = 0.f;

    // 처음에는 꺼놓기
    ProjectileMovement->Deactivate();

	// OnComponentHit 연결은 ProjectileMesh로!
	ProjectileMesh->OnComponentHit.AddDynamic(this, &ARangeHitActorBase::OnProjectileHit);

	// CollisionBox는 오버랩 감지만
	CollisionBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	CollisionBox->SetCollisionResponseToAllChannels(ECR_Ignore);
	CollisionBox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap); // 필요 시
}

void ARangeHitActorBase::OnProjectileHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	// 적군이면 무시
	if (Cast<AEnemyBase>(OtherActor) || Cast<AHitActorBase>(OtherActor))
		return;

	// 자기 자신이나 자식 액터면 무시
	if (OtherActor == this || OtherActor == GetOwner() || OtherActor->GetOwner() == GetOwner())
		return;

	// 충돌 처리
	if (OtherActor)
	{
		//OnDeactivated();
		//ProjectileMovement->Deactivate();
	}
}


