// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "HitActor/HitActorBase.h"
#include "RangeHitActorBase.generated.h"

class UNiagaraSystem;
class UProjectileMovementComponent;

/**
 * 
 */
UCLASS()
class MULTIPLAYERGAME_API ARangeHitActorBase : public AHitActorBase
{
	GENERATED_BODY()
	
public:

	ARangeHitActorBase();

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	UProjectileMovementComponent* ProjectileMovement;

	UFUNCTION()
	virtual void OnProjectileHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);
};
