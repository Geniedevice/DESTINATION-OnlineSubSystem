// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Projectiles/ProjectileBase.h"
#include "AbilitySystem/RPGAbilityTypes.h"
#include "BazookaProjectileBase.generated.h"

struct FProjectileParams;
class USphereComponent;
class UProjectileMovementComponent;
class UCollisionComponent;

/**
 * 
 */
UCLASS()
class MULTIPLAYERGAME_API ABazookaProjectileBase : public AProjectileBase
{
	GENERATED_BODY()
	
public:
	ABazookaProjectileBase();

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_BazookaSpawnImpactEffect(const FVector& ImpactLocation, const FRotator& ImpactRotation);

protected:

	virtual void BeginPlay() override;
	
	virtual void OnSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult) override;

	virtual void OnProjectileHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit) override;

private:

	UPROPERTY(VisibleAnywhere, meta = (AllowPrivateAccess = true))
	TObjectPtr<USphereComponent > CollisionComponent;
};
