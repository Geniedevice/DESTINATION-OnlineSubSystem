// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/RPGAbilityTypes.h"
#include "Projectiles/ProjectileBase.h"
#include "SniperProjectileBase.generated.h"

struct FProjectileParams;
class USphereComponent;
class UProjectileMovementComponent;

UCLASS()
class MULTIPLAYERGAME_API ASniperProjectileBase : public AProjectileBase
{
	GENERATED_BODY()
	
public:
	ASniperProjectileBase();

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_SniperSpawnImpactEffect(const FVector& ImpactLocation, const FRotator& ImpactRotation);

protected:

	virtual void BeginPlay() override;

	virtual void OnSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult) override;

	virtual void OnProjectileHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit) override;

};
