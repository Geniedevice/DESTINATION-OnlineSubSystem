// Copyright Epic Games, Inc. All Rights Reserved.

#include "Character/MultiPlayerGameCharacter.h"

#include "Engine/LocalPlayer.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Game/PlayerState/RPGPlayerState.h"
#include "Data/CharacterClassInfo.h"
#include "Libraries/RPGAbilitySystemLibrary.h"
#include "AbilitySystem/AttributeSet/RPGAttributeSet.h"
#include "AbilitySystem/RPGAbilitySystemComponent.h"

DEFINE_LOG_CATEGORY(LogTemplateCharacter);

AMultiPlayerGameCharacter::AMultiPlayerGameCharacter()
{
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
		
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	GetCharacterMovement()->bOrientRotationToMovement = true;	
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f); 

	GetCharacterMovement()->JumpZVelocity = 700.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f; 
	CameraBoom->bUsePawnControlRotation = true; 

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false; 

	DynamicProjectilesSpawnPoint = CreateDefaultSubobject<USceneComponent>("ProjectileSpawnPoint");
	DynamicProjectilesSpawnPoint->SetupAttachment(GetRootComponent());

	ImpulseForce = 1.f;

}

void AMultiPlayerGameCharacter::UpgradeSniper()
{
	SniperStat += 1;
}

void AMultiPlayerGameCharacter::UpgradeShotgun()
{
	ShotgunStat += 1;
}

void AMultiPlayerGameCharacter::UpgradeMinigun()
{
	MinigunStat += 1;
}

void AMultiPlayerGameCharacter::UpgradeBazooka()
{
	BazookaStat += 1;
}

int AMultiPlayerGameCharacter::GetSniper()
{
	return SniperStat;
}

int AMultiPlayerGameCharacter::GetShotgun()
{
	return ShotgunStat;
}

int AMultiPlayerGameCharacter::GetMinigun()
{
	return MinigunStat;
}

int AMultiPlayerGameCharacter::GetBazooka()
{
	return BazookaStat;
}

USceneComponent* AMultiPlayerGameCharacter::GetDynamicSpawnPoint_Implementation()
{
	return DynamicProjectilesSpawnPoint;
}

void AMultiPlayerGameCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (HasAuthority())
	{
		InitAbilityActorInfo();
	}
}

void AMultiPlayerGameCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();

	GetWorld()->GetTimerManager().SetTimerForNextTick(this, &AMultiPlayerGameCharacter::TryInitASC);
}

UAbilitySystemComponent* AMultiPlayerGameCharacter::GetAbilitySystemComponent() const
{
	return RPGAbilitySystemComp;
}

void AMultiPlayerGameCharacter::TryInitASC()
{

	if (ARPGPlayerState* RPGPlayerState = GetPlayerState<ARPGPlayerState>())
	{
		RPGAbilitySystemComp = RPGPlayerState->GetRPGAbilitySystemComponent();

		if (IsValid(RPGAbilitySystemComp))
		{
			RPGAttributes = RPGPlayerState->GetRPGAttributes();
			RPGAbilitySystemComp->InitAbilityActorInfo(RPGPlayerState, this);
			BindCallbacksToDependncies();

			if (HasAuthority())
			{
				InitClassDefaults();
			}

			UE_LOG(LogTemp, Warning, TEXT("? ASC Init 성공!"));
		}
		else
		{
			// 아직 ASC가 없으면 0.1초 뒤 다시 시도
			UE_LOG(LogTemp, Warning, TEXT("? ASC 아직 없음, 다시 시도"));
			FTimerHandle RetryTimer;
			GetWorld()->GetTimerManager().SetTimer(RetryTimer, this, &AMultiPlayerGameCharacter::TryInitASC, 0.1f, false);
		}
	}
}

void AMultiPlayerGameCharacter::BeginPlay()
{
	// Call the base class  
	Super::BeginPlay();
}

void AMultiPlayerGameCharacter::InitAbilityActorInfo()
{

	if (ARPGPlayerState* RPGPlayerState = GetPlayerState<ARPGPlayerState>())
	{
		RPGAbilitySystemComp = RPGPlayerState->GetRPGAbilitySystemComponent();
		RPGAttributes = RPGPlayerState->GetRPGAttributes();

		if (IsValid(RPGAbilitySystemComp))
		{
			RPGAbilitySystemComp->InitAbilityActorInfo(RPGPlayerState, this);
			BindCallbacksToDependncies();

			if (HasAuthority())
			{
				InitClassDefaults();
			}
		}
	}
}

void AMultiPlayerGameCharacter::InitClassDefaults()
{
	if (!CharacterTag.IsValid())
	{
		UE_LOG(LogTemp, Warning, TEXT("NoCharacter Tag Selected In This Character %s"), *GetNameSafe(this));
	}
	else if (UCharacterClassInfo* ClassInfo = URPGAbilitySystemLibrary::GetCharacterClassDefaultInfo(this))
	{
		if (const FCharacterClassDefaultInfo* SelectedClassInfo = ClassInfo->ClassDefaultInfoMap.Find(CharacterTag))
		{
			if (IsValid(RPGAbilitySystemComp))
			{
				RPGAbilitySystemComp->AddCharacterAbilities(SelectedClassInfo->StartingAbilities);
				RPGAbilitySystemComp->AddCharacterPassiveAbilities(SelectedClassInfo->StartingPassives);
				RPGAbilitySystemComp->InitializeDefaultAttributes(SelectedClassInfo->DefaultAttributes);
			}
		}
	}

}

void AMultiPlayerGameCharacter::BindCallbacksToDependncies()
{
	if (IsValid(RPGAbilitySystemComp) && IsValid(RPGAttributes))
	{
		RPGAbilitySystemComp->GetGameplayAttributeValueChangeDelegate(RPGAttributes->GetHealthAttribute()).AddLambda
		(
			[this](const FOnAttributeChangeData& Data)
			{
				OnHealthChanged(Data.NewValue, RPGAttributes->GetMaxHealth());

				if (RPGAttributes->GetHealth() <= 0)
				{
					Dead = true;
				}
			}
		);

		RPGAbilitySystemComp->GetGameplayAttributeValueChangeDelegate(RPGAttributes->GetShieldAttribute()).AddLambda
		(
			[this](const FOnAttributeChangeData& Data)
			{
				OnShieldChanged(Data.NewValue, RPGAttributes->GetMaxShield());
			}
		);
	}
}

void AMultiPlayerGameCharacter::BroadcastInitialValues()
{
	if (IsValid(RPGAttributes))
	{
		OnHealthChanged(RPGAttributes->GetHealth(), RPGAttributes->GetMaxHealth());
		OnShieldChanged(RPGAttributes->GetShield(), RPGAttributes->GetMaxShield());
	}
}

//////////////////////////////////////////////////////////////////////////
// Input

void AMultiPlayerGameCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	//Add Input Mapping Context
	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}

	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) 
	{
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AMultiPlayerGameCharacter::Move);
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AMultiPlayerGameCharacter::Look);
	}
	else
	{
		UE_LOG(LogTemplateCharacter, Error, TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

void AMultiPlayerGameCharacter::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		// find out which way is forward
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// get forward vector
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	
		// get right vector 
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		// add movement 
		AddMovementInput(ForwardDirection, MovementVector.Y);
		AddMovementInput(RightDirection, MovementVector.X);
	}
}

void AMultiPlayerGameCharacter::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(LookAxisVector.X);
		AddControllerPitchInput(LookAxisVector.Y);
	}
}