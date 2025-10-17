// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/EnemyAIController.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

AEnemyAIController::AEnemyAIController()
{
	// Tick 사용 안 함 (최적화 목적)
	PrimaryActorTick.bCanEverTick = false;

	// AI Perception 안 쓸 경우 제거
	bAttachToPawn = true;

}

void AEnemyAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	// 혹시 모를 회전 설정 보강 (선택 사항)
	if (ACharacter* ControlledCharacter = Cast<ACharacter>(InPawn))
	{
		ControlledCharacter->bUseControllerRotationYaw = false;
		ControlledCharacter->GetCharacterMovement()->bOrientRotationToMovement = true;
	}
}
