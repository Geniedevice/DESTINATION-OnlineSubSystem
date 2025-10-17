// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/RPGAbilityTypes.h"
#include "GameFramework/Actor.h"
#include "ProjectileBase.generated.h"

struct FProjectileParams;
class UNiagaraSystem;
class USphereComponent;
class UProjectileMovementComponent;

UCLASS()
class MULTIPLAYERGAME_API AProjectileBase : public AActor
{
	GENERATED_BODY()
	
public:	
	AProjectileBase();

	void SetProjectileParams(const FProjectileParams& Params);

	UPROPERTY(BlueprintReadWrite, Replicated)
	FDamageEffectInfo DamageEffectInfo;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (AllowPrivateAccess = true), Replicated)
	TObjectPtr<UNiagaraSystem> ImpactEffect;

	UPROPERTY(VisibleAnywhere, meta = (AllowPrivateAccess = true))
	TObjectPtr<USphereComponent> OverlapSphere;

	UFUNCTION()
	void OnNiagaraFinished(UNiagaraComponent* PSystem);

	void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const;

	UFUNCTION(NetMulticast, Unreliable)
	void Multicast_SpawnImpactEffect(FVector Location, FRotator Rotation);

protected:

	float RemainingRicochetCount = 4.f;

	UPROPERTY()
	TObjectPtr<UProjectileMovementComponent> ProjectileMovementComponent;

	virtual void BeginPlay() override;

	UFUNCTION()
	virtual void OnSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	virtual void OnProjectileHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);
private:

	UPROPERTY(BlueprintReadWrite,VisibleAnywhere, meta = (AllowPrivateAccess = true), Replicated)
	TObjectPtr<UStaticMeshComponent> ProjectileMesh;

};