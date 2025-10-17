// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/EnemyBase.h"

#include "AbilitySystem/RPGAbilitySystemComponent.h"
#include "AbilitySystem/AttributeSet/RPGAttributeSet.h"
#include "Libraries/RPGAbilitySystemLibrary.h"
#include "Data/CharacterClassInfo.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Actor.h" 
#include "Engine/EngineTypes.h"  
#include "Components/CapsuleComponent.h"
#include "Net/UnrealNetwork.h"
#include "Kismet/GameplayStatics.h"

#include "AI/AIControllerPoolManager.h"
#include "Game/GameMode/RPGGameMode.h"
#include "AI/EnemyAIController.h"

AEnemyBase::AEnemyBase()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;

	bUseControllerRotationYaw = false;
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->MaxWalkSpeed = MoveSpeed;

	RPGAbilitySystemComp = CreateDefaultSubobject<URPGAbilitySystemComponent>("AbilitySystemComponent");
	RPGAbilitySystemComp->SetIsReplicated(true);
	RPGAbilitySystemComp->SetReplicationMode(EGameplayEffectReplicationMode::Minimal);

	RPGAttributes = CreateDefaultSubobject<URPGAttributeSet>("AttributeSet");
}

void AEnemyBase::BeginPlay()
{
	Super::BeginPlay();

	BindCallbacksToDependncies();
	InitAbilityActorInfo();

	MoveSpeed = FMath::FRandRange(MoveSpeed - 200, MoveSpeed);

	if (UCharacterMovementComponent* MoveComp = GetCharacterMovement())
	{
		MoveComp->SetMovementMode(MOVE_Walking);
		MoveComp->MaxWalkSpeed = MoveSpeed;
	}

}

UAbilitySystemComponent* AEnemyBase::GetAbilitySystemComponent() const
{
	return RPGAbilitySystemComp;
}

URPGAttributeSet* AEnemyBase::GetAttributes() const
{
	return RPGAttributes;
}

void AEnemyBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AEnemyBase, bInitAttributes);
}

void AEnemyBase::ReviveAtLocation(const FVector& Location)
{
	SetActorLocation(Location, false, nullptr, ETeleportType::TeleportPhysics);
	SetActorHiddenInGame(false);
	SetActorEnableCollision(true);

	GetMesh()->bPauseAnims = false;
	GetMesh()->bNoSkeletonUpdate = false;
	GetMesh()->SetVisibility(true, true);
	GetMesh()->SetComponentTickEnabled(true);

	Dead = false;

	// Movement 컴포넌트 초기화
	if (UCharacterMovementComponent* MoveComp = GetCharacterMovement())
	{
		MoveComp->SetComponentTickEnabled(true);
		MoveComp->Activate(true);
		MoveComp->GravityScale = 1.0f;
		MoveComp->SetMovementMode(MOVE_Walking);
		MoveComp->StopMovementImmediately();

		MoveSpeed = FMath::FRandRange(MoveSpeed - 200, MoveSpeed);
		MoveComp->MaxWalkSpeed = MoveSpeed;
	}

	// Actor Tick 다시 활성화
	//SetActorTickEnabled(true);
	//PrimaryActorTick.SetTickFunctionEnable(true);

	// 모든 메쉬 컴포넌트 다시 보이게
	TArray<UMeshComponent*> MeshComps;
	GetComponents<UMeshComponent>(MeshComps);
	for (auto MC : MeshComps)
	{
		MC->SetHiddenInGame(false);
		MC->SetVisibility(true);
		MC->SetComponentTickEnabled(true);
	}

	if (USkeletalMeshComponent* Me = GetMesh())
	{
		Me->SetSimulatePhysics(false);

		// 먼저 액터 자체를 이동
		SetActorLocation(Location);
		SetActorRotation(FRotator(0.f, 0.f, 0.f));

		// 메시를 캡슐 기준 아래로 위치 (부활 위치 기준)
		Me->SetRelativeLocation(FVector(0.0f, 0.0f, -GetCapsuleComponent()->GetUnscaledCapsuleHalfHeight()));
		Me->SetRelativeRotation(FRotator(0.f, -90.f, 0.f)); // yaw -90도 줘야 정면을 봄

		Me->SetHiddenInGame(false);
		Me->SetVisibility(true);
		Me->bPauseAnims = false;
		Me->bNoSkeletonUpdate = false;
	}

	// 체력 리셋
	if (GetAttributes())
	{
		GetAttributes()->SetHealth(GetAttributes()->GetMaxHealth());
	}

	if (RootComponent)
	{
		RootComponent->SetVisibility(true, true);
	}

	ARPGGameMode* GM = Cast<ARPGGameMode>(UGameplayStatics::GetGameMode(GetWorld()));
	if (!GM) return;

	AAIControllerPoolManager* Pool = GM->GetAIControllerPoolManager();
	if (!Pool) return;

	CurrentAIController = Pool->AcquireAIController();
	if (CurrentAIController)
	{
		CurrentAIController->Possess(this);
		CurrentAIController->SetActorTickEnabled(true);
	}
}

void AEnemyBase::Reserve()
{
	// 시각, 충돌 끄기
	Dead = true;
	GetCharacterMovement()->GravityScale = 1.0f;
	SetActorHiddenInGame(true);
	SetActorTickEnabled(false);
	SetActorEnableCollision(false);

	// 애니메이션 중단
	GetMesh()->bPauseAnims = true;
	GetMesh()->bNoSkeletonUpdate = true;
	GetMesh()->SetVisibility(false, true);
	GetMesh()->SetComponentTickEnabled(false);


	// 이동 멈춤
	GetCharacterMovement()->StopMovementImmediately();
	GetCharacterMovement()->Deactivate();

	if (CurrentAIController)
	{
		ARPGGameMode* GM = Cast<ARPGGameMode>(UGameplayStatics::GetGameMode(GetWorld()));
		if (GM)
		{
			AAIControllerPoolManager* Pool = GM->GetAIControllerPoolManager();
			if (Pool)
			{
				Pool->ReleaseAIController(CurrentAIController);
			}
		}

		CurrentAIController = nullptr;
	}
}

void AEnemyBase::OnRep_InitAttributes()
{
	BroadcastInitialValues();
}

void AEnemyBase::InitAbilityActorInfo()
{
	if (IsValid(RPGAbilitySystemComp) && IsValid(RPGAttributes))
	{
		RPGAbilitySystemComp->InitAbilityActorInfo(this,this);

		if (HasAuthority())
		{
			InitClassDefaults();
			BroadcastInitialValues();
		}
	}
}

void AEnemyBase::InitClassDefaults()
{
	if (!CharacterTag.IsValid())
	{
		UE_LOG(LogTemp, Warning, TEXT("No Character Tag Selected In This Character %s"), *GetNameSafe(this));
	}

	else if (UCharacterClassInfo* ClassInfo = URPGAbilitySystemLibrary::GetCharacterClassDefaultInfo(this))
	{
		if (const FCharacterClassDefaultInfo* SelectedClass = ClassInfo->ClassDefaultInfoMap.Find(CharacterTag))
		{
			if (IsValid(RPGAbilitySystemComp))
			{
				RPGAbilitySystemComp->AddCharacterAbilities(SelectedClass->StartingAbilities);
				RPGAbilitySystemComp->AddCharacterPassiveAbilities(SelectedClass->StartingPassives);
				RPGAbilitySystemComp->InitializeDefaultAttributes(SelectedClass->DefaultAttributes);
			}
		}
	}
}

void AEnemyBase::BindCallbacksToDependncies()
{
	if (IsValid(RPGAbilitySystemComp) && IsValid(RPGAttributes))
	{
		RPGAbilitySystemComp->GetGameplayAttributeValueChangeDelegate(RPGAttributes->GetHealthAttribute()).AddLambda(
			[this](const FOnAttributeChangeData& Data)
			{
				OnHealthChanged(Data.NewValue, RPGAttributes->GetMaxHealth());

				if (RPGAttributes->GetHealth() <= 0 && GetCharacterMovement()->GravityScale == 1.0f)
				{
					OnDieEvent();

					GetMesh()->SetSimulatePhysics(true);

					// 움직임 완전 정지
					GetCharacterMovement()->StopMovementImmediately();
					GetCharacterMovement()->DisableMovement();

					// 중력 영향 제거
					GetCharacterMovement()->GravityScale = 0.0f;

					GetWorld()->GetTimerManager().SetTimer(DeathHandle, this, &AEnemyBase::Reserve, 1.5f, false);
				}
			}
		);

		RPGAbilitySystemComp->GetGameplayAttributeValueChangeDelegate(RPGAttributes->GetShieldAttribute()).AddLambda(
			[this](const FOnAttributeChangeData& Data)
			{
				OnShieldChanged(Data.NewValue, RPGAttributes->GetMaxShield());
			}
		);

		if (HasAuthority())
		{
			RPGAbilitySystemComp->OnAttributesGiven.AddLambda(
				[this]
				{
					bInitAttributes = true;
				}
			);
		}
	}
}

void AEnemyBase::BroadcastInitialValues()
{
	if (IsValid(RPGAttributes))
	{
		OnHealthChanged(RPGAttributes->GetHealth(), RPGAttributes->GetMaxHealth());
		OnShieldChanged(RPGAttributes->GetShield(), RPGAttributes->GetMaxShield());
	}
}


