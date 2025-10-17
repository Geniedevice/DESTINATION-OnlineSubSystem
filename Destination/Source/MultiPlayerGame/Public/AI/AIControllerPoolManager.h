// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AIController.h"
#include "AIControllerPoolManager.generated.h"

class AEnemyAIController;

UCLASS()
class MULTIPLAYERGAME_API AAIControllerPoolManager : public AActor
{
	GENERATED_BODY()
	
public:
    AEnemyAIController* AcquireAIController();
    void ReleaseAIController(AEnemyAIController* Controller);

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY()
    TArray<AEnemyAIController*> AvailableControllers;

    UPROPERTY()
    TArray<AEnemyAIController*> InUseControllers;

    UPROPERTY(EditAnywhere)
    int32 PoolSize = 92; // 필요에 따라 조정

    void InitializePool();

};
