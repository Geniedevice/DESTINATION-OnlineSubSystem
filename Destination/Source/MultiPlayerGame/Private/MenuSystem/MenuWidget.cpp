// Fill out your copyright notice in the Description page of Project Settings.


#include "MenuSystem/MenuWidget.h"

void UMenuWidget::SetMenuInterface(IMenuInterface* _MenuInterface)
{
    this->MenuInterface = _MenuInterface;
}

void UMenuWidget::Setup()
{
    this->SetIsFocusable(true);
    this->AddToViewport();

    UWorld* World = GetWorld();
    if (!ensure(World != nullptr))
        return;

    APlayerController* PlayerController = World->GetFirstPlayerController();
    if (!ensure(PlayerController != nullptr))
        return;

    FInputModeUIOnly InputModeData;
    InputModeData.SetWidgetToFocus(this->TakeWidget());
    InputModeData.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);

    PlayerController->SetInputMode(InputModeData);

    PlayerController->bShowMouseCursor = true;
}

void UMenuWidget::InSetup()
{
    this->SetIsFocusable(true);
    this->AddToViewport();

    UWorld* World = GetWorld();
    if (!ensure(World != nullptr))
        return;
}

void UMenuWidget::Teardown()
{
    this->RemoveFromParent();

    UWorld* World = GetWorld();
    if (!ensure(World != nullptr))
        return;

    APlayerController* PlayerController = World->GetFirstPlayerController();
    if (!ensure(PlayerController != nullptr))
        return;

    FInputModeGameOnly InputModeData;

    PlayerController->SetInputMode(InputModeData);

    PlayerController->bShowMouseCursor = false;
}
