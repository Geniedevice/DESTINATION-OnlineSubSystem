// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/PlayerController/RPGPlayerController.h"

#include "Inventory/InventoryComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "Net/UnrealNetwork.h"
#include "UI/WidgetControllers/InventoryWidgetController.h"
#include "UI/RPGSystemWidget.h"
#include "Input/RPGSystemInputComponent.h"
#include "AbilitySystem/RPGAbilitySystemComponent.h"
#include "Equipment/EquipmentManagerComponent.h"
#include "Game/PlayerState/RPGPlayerState.h"
#include "Blueprint/UserWidget.h"
#include "Framework/Application/SlateApplication.h"
#include "Kismet/GameplayStatics.h"
#include "AbilityCardManager.h"
#include "AbilitySystem/RPGAbilityTypes.h"
#include "Data/AbilityCardInfo.h"
#include "Game/GameMode/RPGGameMode.h"
#include "AbilityCardManager.h"
#include <Libraries/RPGAbilitySystemLibrary.h>

ARPGPlayerController::ARPGPlayerController()
{
	bReplicates = true;

	InventoryComponent = CreateDefaultSubobject<UInventoryComponent>("InventoryComponent");
	InventoryComponent->SetIsReplicated(true);

	EquipmentComponent = CreateDefaultSubobject<UEquipmentManagerComponent>("EquipmentComponent");
}

void ARPGPlayerController::ShowRewardUI()
{
	if (RewardWidget)
	{
		RewardWidget->RemoveFromParent();
		RewardWidget = nullptr;
	}

	RewardWidget = CreateWidget<UUserWidget>(this, RewardWidgetClass);
	if (RewardWidget)
	{
		RewardWidget->AddToViewport();
		RewardWidget->SetVisibility(ESlateVisibility::Visible);

		// 마우스 입력 비활성화
		RewardWidget->SetIsEnabled(false);

		FInputModeUIOnly InputMode;
		InputMode.SetWidgetToFocus(RewardWidget->TakeWidget());
		InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		SetInputMode(InputMode);

		bShowMouseCursor = true;

		/*UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 0.01f);*/

		// 일정 시간 후 클릭 활성화
		FTimerHandle EnableClickHandle;
		GetWorld()->GetTimerManager().SetTimer(EnableClickHandle, this, &ARPGPlayerController::EnableRewardWidgetClick, 0.01f, false);
	}
}

void ARPGPlayerController::Client_ShowRewardUI_Implementation()
{
	// 이 코드는 각 클라이언트에서 실행되므로,
	// UI 위젯을 안전하게 생성하고 화면에 추가할 수 있습니다.
	ShowRewardUI();
}

void ARPGPlayerController::EnableRewardWidgetClick()
{
	if (RewardWidget)
	{
		RewardWidget->SetIsEnabled(true);
		RewardWidget->SetKeyboardFocus();
	}
}

UUserWidget* ARPGPlayerController::GetRewardUIWidget()
{
	return RewardWidget;
}

UAbilityCardManager* ARPGPlayerController::GetAbilityCardManager()
{
	return CardManager;
}

FAbilityCardParams ARPGPlayerController::GetAbilityCardInfo(int32 AbilityID)
{
	//if (CardManager && CardManager->RuntimeCards.Contains(AbilityID))
	//{
	//	return *CardManager->RuntimeCards.Find(AbilityID); // Key에 해당하는 Value 반환
	//}

	if (UAbilityCardInfo* CardInfo = URPGAbilitySystemLibrary::GetAbilityCardInfo(this))
	{
		return *CardInfo->AbilityCardInfoMap.Find(AbilityID);
	}

	return FAbilityCardParams(); // 기본값 반환
}

void ARPGPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (URPGSystemInputComponent* RPGInputComp = Cast<URPGSystemInputComponent>(InputComponent))
	{
		RPGInputComp->BindAbilityActions(RPGInputConfig, this, &ThisClass::AbilityInputPressed, &ThisClass::AbilityInputReleased);
	}
}

void ARPGPlayerController::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ARPGPlayerController, InventoryComponent);
}

void ARPGPlayerController::BeginPlay()
{
	Super::BeginPlay();

	BindCallbacksToDependecies();

	CardManager = NewObject<UAbilityCardManager>(this, UAbilityCardManager::StaticClass());

	// 서버에서만 데이터 초기화
	if (HasAuthority())
	{
		ARPGGameMode* GM = Cast<ARPGGameMode>(UGameplayStatics::GetGameMode(this));
		if (GM && GM->GetAbilityCardInfo())
		{
			CardManager->Initialize(GM->GetAbilityCardInfo());
		}
	}

}

void ARPGPlayerController::AbilityInputPressed(FGameplayTag InputTag)
{
	if (IsValid(GetRPGAbilitySystemComponent()))
	{
		RPGAbilitySystemComp->AbilityInputPressed(InputTag);
	}
}

void ARPGPlayerController::AbilityInputReleased(FGameplayTag InputTag)
{
	if (IsValid(GetRPGAbilitySystemComponent()))
	{
		RPGAbilitySystemComp->AbilityInputReleased(InputTag);
	}
}


URPGAbilitySystemComponent* ARPGPlayerController::GetRPGAbilitySystemComponent()
{
	if (!IsValid(RPGAbilitySystemComp))
	{
		if (const ARPGPlayerState* RPGPlayerState = GetPlayerState<ARPGPlayerState>())
		{
			RPGAbilitySystemComp = RPGPlayerState->GetRPGAbilitySystemComponent();
		}
	}

	return RPGAbilitySystemComp;
}

void ARPGPlayerController::BindCallbacksToDependecies()
{
	if (IsValid(InventoryComponent)&& IsValid(EquipmentComponent))
	{
		InventoryComponent->EquipmentItemDelegate.AddLambda(
			[this](const TSubclassOf<UEquipmentDefinition>& EquipmentDefinition, const FEquipmentEffectPackage& EffectPackage)
			{
				if (IsValid(EquipmentComponent))
				{
					EquipmentComponent->EquipItem(EquipmentDefinition, EffectPackage);
				}
			}
		);

		EquipmentComponent->EquipmentList.UnEquippedEntryDelegate.AddLambda(
			[this](const FRPGEquipmentEntry& UnEquippedEntry)
			{
				if (IsValid(InventoryComponent))
				{
					InventoryComponent->AddUnEquippedItemEntry(UnEquippedEntry.EntryTag, UnEquippedEntry.EffectPackage);
				}
			}
		);
	}
}

UInventoryComponent* ARPGPlayerController::GetInventoryComponent_Implementation()
{
	return InventoryComponent;
}

void ARPGPlayerController::SetDynamicProjectile_Implementation(const FGameplayTag& ProjectileTag, int32 AbilityLevel)
{
	/*if (IsValid(RPGAbilitySystemComp))
	{
		RPGAbilitySystemComp->SetDynamicProjectile(ProjectileTag, AbilityLevel);
	}*/
	if (!IsValid(RPGAbilitySystemComp))
	{
		if (const ARPGPlayerState* RPGPlayerState = GetPlayerState<ARPGPlayerState>())
		{
			RPGAbilitySystemComp = RPGPlayerState->GetRPGAbilitySystemComponent();
		}
	}
}

UAbilitySystemComponent* ARPGPlayerController::GetAbilitySystemComponent() const
{
	return UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetPawn());
}

UInventoryWidgetController* ARPGPlayerController::GetInventoryWidgetController()
{
	if (!IsValid(InventoryWidgetController))
	{
		InventoryWidgetController = NewObject<UInventoryWidgetController>(this, InventoryWidgetControllerClass);
		InventoryWidgetController->SetOwingActor(this);
		InventoryWidgetController->BindCallbacksToDependencies();
	}
	return InventoryWidgetController;
}

void ARPGPlayerController::CreateRewardWidget()
{
	if (UUserWidget* Widget = CreateWidget<UUserWidget>(this, RewardWidgetClass))
	{
		RewardWidget = Cast<UUserWidget>(Widget);
		RewardWidget->AddToViewport();

		RewardWidget->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void ARPGPlayerController::CreateOptionWidget()
{
	if (UUserWidget* Widget = CreateWidget<UUserWidget>(this, OptionWidgetClass))
	{
		OptionWidget = Cast<UUserWidget>(Widget);
		OptionWidget->AddToViewport();
		OptionWidget->SetVisibility(ESlateVisibility::Visible);

		FInputModeUIOnly InputMode;
		InputMode.SetWidgetToFocus(OptionWidget->TakeWidget());
		InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		SetInputMode(InputMode);
		bShowMouseCursor = true;

		OptionWidget->SetKeyboardFocus();

		/*UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 0.01f);*/
	}
}

void ARPGPlayerController::CreateDeadWidget()
{
	if (UUserWidget* Widget = CreateWidget<UUserWidget>(this, DeadWidgetClass))
	{
		DeadWidget = Cast<UUserWidget>(Widget);
		DeadWidget->AddToViewport();
		DeadWidget->SetVisibility(ESlateVisibility::Visible);

		/*FTimerHandle TimerHandle;
		GetWorld()->GetTimerManager().SetTimer(TimerHandle, [this]() {
			FInputModeUIOnly InputMode;
			InputMode.SetWidgetToFocus(DeadWidget->TakeWidget());
			InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
			SetInputMode(InputMode);
			bShowMouseCursor = true;

			DeadWidget->SetKeyboardFocus();

			UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 0.1f);
			}, 0.01f, false);*/
	}
}

void ARPGPlayerController::CreateInventoryWidget()
{
	if (UUserWidget* Widget = CreateWidget<URPGSystemWidget>(this, InventoryWidgetClass))
	{
		InventoryWidget = Cast<URPGSystemWidget>(Widget);
		InventoryWidget->SetWidgetController(GetInventoryWidgetController());
		InventoryWidgetController->BroadcastInitialValues();
		InventoryWidget->AddToViewport();
	}
}
