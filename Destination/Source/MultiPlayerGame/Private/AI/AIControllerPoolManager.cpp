// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/AIControllerPoolManager.h"

#include "Actors/ZombieSpawnerActor.h"
#include "AI/EnemyAIController.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"


void AAIControllerPoolManager::BeginPlay()
{
    Super::BeginPlay();
    InitializePool();
}

void AAIControllerPoolManager::InitializePool()
{
    UWorld* World = GetWorld();
    if (!World) return;

    // 1. 스포너 액터들 찾기
    TArray<AActor*> FoundSpawners;
    UGameplayStatics::GetAllActorsOfClass(World, AZombieSpawnerActor::StaticClass(), FoundSpawners);

    // 2. 총 풀 사이즈 계산
    int32 TotalPoolSize = 0;
    for (AActor* Actor : FoundSpawners)
    {
        AZombieSpawnerActor* Spawner = Cast<AZombieSpawnerActor>(Actor);
        if (Spawner)
        {
            TotalPoolSize += Spawner->GetPoolSize();
        }
    }

    // 3. AIController 생성
    for (int32 i = 0; i < TotalPoolSize; ++i)
    {
        AEnemyAIController* NewController = World->SpawnActor<AEnemyAIController>(AEnemyAIController::StaticClass());
        if (NewController)
        {
            NewController->SetActorTickEnabled(false);
            NewController->SetActorHiddenInGame(true);
            AvailableControllers.Add(NewController);
        }
    }
}

AEnemyAIController* AAIControllerPoolManager::AcquireAIController()
{
    if (AvailableControllers.Num() == 0) return nullptr;

    AEnemyAIController* Controller = AvailableControllers.Pop();
    InUseControllers.Add(Controller);
    Controller->SetActorHiddenInGame(false);
    return Controller;
}

void AAIControllerPoolManager::ReleaseAIController(AEnemyAIController* Controller)
{
    if (!Controller) return;

    Controller->UnPossess();
    Controller->SetActorHiddenInGame(true);
    Controller->SetActorTickEnabled(false);
    InUseControllers.Remove(Controller);
    AvailableControllers.Add(Controller);
}

