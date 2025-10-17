// Fill out your copyright notice in the Description page of Project Settings.

#include "Actors/ZombieSpawnerActor.h"
#include "Character/EnemyBase.h"
#include "Components/BoxComponent.h"
#include "AbilitySystemComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "AbilitySystem/AttributeSet/RPGAttributeSet.h"
#include "Projectiles/ProjectileBase.h"
#include "AbilitySystemGlobals.h"
#include "TimerManager.h"
#include "Kismet/KismetMathLibrary.h"
#include "AIController.h"
#include <NiagaraFunctionLibrary.h>
#include <Kismet/GameplayStatics.h>
#include <Game/PlayerController/RPGPlayerController.h>
#include <Net/UnrealNetwork.h>

AZombieSpawnerActor::AZombieSpawnerActor()
{
	PrimaryActorTick.bCanEverTick = true;
	bReplicates = true;
	SetReplicateMovement(true);
	
	SpawnerMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SpawnerMesh"));
	RootComponent = SpawnerMesh;

	CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
	CollisionBox->SetupAttachment(GetRootComponent());

	CollisionBox->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	CollisionBox->OnComponentBeginOverlap.AddDynamic(this, &AZombieSpawnerActor::OnBoxBeginOverlap);
}	

void AZombieSpawnerActor::BeginPlay()
{
	Super::BeginPlay(); 

	bIsActive = true;

	if (HasAuthority()) // Server-only logic to create the zombie pool.
	{
		for (int32 i = 0; i < PoolSize; i++)
		{
			if (ZombieClass)
			{
				FActorSpawnParameters SpawnParams;
				SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
				SpawnParams.bNoFail = true;
				SpawnParams.Owner = this;
				SpawnParams.Instigator = nullptr;

				AEnemyBase* NewZombie = GetWorld()->SpawnActor<AEnemyBase>(ZombieClass, GetActorLocation(), FRotator::ZeroRotator, SpawnParams);
				if (NewZombie)
				{
					NewZombie->SetReplicates(true);
					NewZombie->SetReplicateMovement(true);

					NewZombie->Dead = true;
					NewZombie->SetActorHiddenInGame(true);
					NewZombie->SetActorEnableCollision(false);
					NewZombie->SetActorTickEnabled(false);
					
					//NewZombie->GetMesh()->bPauseAnims = true;
					//NewZombie->GetMesh()->bNoSkeletonUpdate = true;
					NewZombie->GetMesh()->SetVisibility(false, true);
					NewZombie->GetMesh()->SetComponentTickEnabled(false);
					//NewZombie->GetMesh()->LDMaxDrawDistance = 5000.f;
					NewZombie->GetMesh()->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::OnlyTickPoseWhenRendered;

					ZombiePool.Add(NewZombie);
				}
			}
		}

	}
	SetActorHiddenInGame(true);
	SetActorEnableCollision(false);
}

void AZombieSpawnerActor::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AZombieSpawnerActor, Life);
	DOREPLIFETIME(AZombieSpawnerActor, MaxLife);
	DOREPLIFETIME(AZombieSpawnerActor, bIsActive);
	DOREPLIFETIME(AZombieSpawnerActor, WaveCount);
	DOREPLIFETIME(AZombieSpawnerActor, ZombieClass);
	DOREPLIFETIME(AZombieSpawnerActor, DamageEffect);
	DOREPLIFETIME(AZombieSpawnerActor, SpawnRadius);
	DOREPLIFETIME(AZombieSpawnerActor, PoolSize);
	DOREPLIFETIME(AZombieSpawnerActor, ZombiePool);
	DOREPLIFETIME(AZombieSpawnerActor, SpawnerMesh);
}

AEnemyBase* AZombieSpawnerActor::GetZombie()
{
	if (!HasAuthority())
		return nullptr;

	for (AEnemyBase* Zombie : ZombiePool)
	{
		if (Zombie && Zombie->Dead)
		{
			Zombie->ReviveAtLocation(GetRandomSpawnLocation());
			// Call a multicast function on the zombie to handle client-side revives.
			Zombie->OnRevive(); 
			Zombie->Dead = false;
			return Zombie;
		}
	}

	return nullptr;
}

void AZombieSpawnerActor::Initialize()
{
	if (!HasAuthority())
	{
		this->SetActorHiddenInGame(false);
		this->SetActorEnableCollision(true);
		this->SetActorTickEnabled(true);
	}
	else
	{
		bIsActive = true;

		this->SetActorHiddenInGame(false);
		this->SetActorEnableCollision(true);
		this->SetActorTickEnabled(true);

		GetWorldTimerManager().SetTimer(SpawnTimerHandle, this, &AZombieSpawnerActor::TimerCallback_GetZombie, SpawnInterval, true);
	}
}

void AZombieSpawnerActor::ReturnZombie(AEnemyBase* Zombie)
{
	if (!HasAuthority())
		return;

	if (Zombie)
	{
		Zombie->SetActorHiddenInGame(true);
		Zombie->SetActorEnableCollision(false);
		Zombie->SetActorTickEnabled(false);
	}
}

void AZombieSpawnerActor::TimerCallback_GetZombie()
{
	if (!HasAuthority()) return;

	if (bIsActive)
	{
		GetZombie();
	}
}

void AZombieSpawnerActor::OnReward()
{
	if (!HasAuthority()) return;
	
	// 서버에 존재하는 모든 플레이어 컨트롤러를 가져옵니다.
	TArray<AActor*> FoundActors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ARPGPlayerController::StaticClass(), FoundActors);

	// 각 플레이어 컨트롤러에게 RPC를 호출하여 UI를 띄우도록 지시합니다.
	for (AActor* PlayerActor : FoundActors)
	{
		ARPGPlayerController* MyPC = Cast<ARPGPlayerController>(PlayerActor);
		if (MyPC)
		{
			// 클라이언트 함수를 호출합니다.
			// 이 호출은 네트워크를 통해 클라이언트에게 전달됩니다.
			MyPC->Client_ShowRewardUI();
		}
	}

	DeactivateSpawner();
}

void AZombieSpawnerActor::DeactivateSpawner()
{
	bIsActive = false;

	if (!HasAuthority()) return;

	SetActorHiddenInGame(true);
	SetActorEnableCollision(false);
	GetWorldTimerManager().ClearTimer(SpawnTimerHandle);

	GetWorldTimerManager().SetTimer(SpawnTimerHandle, this, &AZombieSpawnerActor::ReactivateSpawner, RespawnDelay, false);
}


void AZombieSpawnerActor::ReactivateSpawner()
{
	if (!HasAuthority()) return;

	Life = MaxLife + LifeAdd;
	MaxLife += LifeAdd;

	bIsActive = true;

	SetActorHiddenInGame(false);
	SetActorEnableCollision(true);

	GetWorldTimerManager().SetTimer(SpawnTimerHandle, this, &AZombieSpawnerActor::TimerCallback_GetZombie, SpawnInterval, true);
}

void AZombieSpawnerActor::OnBoxBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!HasAuthority() || !bIsActive) return;

	AProjectileBase* Bullet = Cast<AProjectileBase>(OtherActor);

	if (Bullet)
	{
		Multicast_SpawnEffect(GetActorLocation(), GetActorRotation());

		--Life;
		if (Life <= 0)
		{
			OnReward();
		}
	}
}

FVector AZombieSpawnerActor::GetRandomSpawnLocation() const
{
	FVector Origin = GetActorLocation();
	float RandomX = FMath::RandRange(-SpawnRadius, SpawnRadius);
	float RandomY = FMath::RandRange(-SpawnRadius, SpawnRadius);

	return FVector(Origin.X + RandomX, Origin.Y + RandomY, Origin.Z);
}

void AZombieSpawnerActor::OnRep_Life()
{
	// Add logic here to update UI on the client when life changes.
}

void AZombieSpawnerActor::Multicast_SpawnEffect_Implementation(FVector ImpactLocation, FRotator ImpactRotation)
{
	// This function executes on all clients.
	if (DamageEffect)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(
			GetWorld(),
			DamageEffect,
			ImpactLocation,
			ImpactRotation,
			FVector(1.0f),
			false,
			true,
			ENCPoolMethod::AutoRelease
		);
	}
}