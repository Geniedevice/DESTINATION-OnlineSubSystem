// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ZombieSpawnerActor.generated.h"

class UNiagaraSystem;
class UBoxComponent;
class AEnemyBase;

UCLASS()
class MULTIPLAYERGAME_API AZombieSpawnerActor : public AActor
{
    GENERATED_BODY()

public:
    AZombieSpawnerActor();

    UFUNCTION(BlueprintCallable, Category = "Spawner")
    int32 GetPoolSize() const { return PoolSize; }

protected:
    // Called when the game starts or when spawned
    virtual void BeginPlay() override;

    // This function is required for replication and should always call the parent version.
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

public:
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Spawning", Replicated)
    int32 WaveCount = 10;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    UBoxComponent* CollisionBox;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", Replicated)
    UStaticMeshComponent* SpawnerMesh;

    // The OnRep function is now used to update the client's UI or state when this variable changes.
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Spawning", ReplicatedUsing = OnRep_Life)
    int32 Life = 10;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Spawning", Replicated)
    int32 MaxLife = 10;

    UPROPERTY(EditAnywhere, Category = "Spawner")
    float RespawnDelay = 10.f;

    UPROPERTY(EditAnywhere, Category = "Spawner")
    float SpawnInterval = 3.f;

    UPROPERTY(EditAnywhere, Category = "Spawner")
    float LifeAdd = 3.f;

    FTimerHandle SpawnTimerHandle;

    // Use a ReplicatedUsing function to handle client-side changes.
    UPROPERTY(EditAnywhere, Category = "Spawner", Replicated)
    bool bIsActive = false;

    UFUNCTION(BlueprintCallable)
    AEnemyBase* GetZombie();

    UFUNCTION(BlueprintCallable)
    void Initialize();

    UFUNCTION(BlueprintCallable)
    void ReturnZombie(AEnemyBase* Zombie);

    UFUNCTION(BlueprintCallable)
    void TimerCallback_GetZombie();

    UFUNCTION(BlueprintCallable)
    void OnReward();

    UFUNCTION(BlueprintCallable)
    void DeactivateSpawner();

    void ReactivateSpawner();

    UFUNCTION()
    void OnBoxBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

private:
    UPROPERTY(EditAnywhere, Category = "Spawner", meta = (AllowPrivateAccess = "true"), Replicated)
    TSubclassOf<AEnemyBase> ZombieClass;

    UPROPERTY(EditAnywhere, Category = "Spawning", Replicated)
    TObjectPtr<UNiagaraSystem> DamageEffect;

    UPROPERTY(EditAnywhere, Category = "Spawning", meta = (ClampMin = "100.0", ClampMax = "2000.0"), Replicated)
    float SpawnRadius = 500.0f;

    UPROPERTY(EditAnywhere, Category = "Spawning", Replicated)
    int32 PoolSize = 50;

    // The zombie pool array is now replicated.
    UPROPERTY(EditDefaultsOnly, Category = "Spawner", meta = (AllowPrivateAccess = "true"), Replicated)
    TArray<TObjectPtr<AEnemyBase>> ZombiePool;

    FVector GetRandomSpawnLocation() const;

    // OnRep functions to handle replication.
    UFUNCTION()
    void OnRep_Life();

    // A multicast RPC to spawn effects on all clients.
    UFUNCTION(NetMulticast, Reliable)
    void Multicast_SpawnEffect(FVector ImpactLocation, FRotator ImpactRotation);
};