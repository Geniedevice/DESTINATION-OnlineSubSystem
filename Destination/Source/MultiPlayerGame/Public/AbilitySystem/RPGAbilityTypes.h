// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffectTypes.h"
#include "Curves/CurveVector.h"
#include "RPGAbilityTypes.generated.h"

class UGameplayEffect;
class AProjectileBase;
class UAbilitySystemComponent;

USTRUCT()
struct FRPGGameplayEffectContext : public FGameplayEffectContext
{
	GENERATED_BODY()

	bool IsCriticalHit() const { return bCriticalHit; }

	void SetIsCriticalHit(const bool InCriticalHit) { bCriticalHit = InCriticalHit; }
	
	//static RPG SYSTEMS_API
	static FRPGGameplayEffectContext* GetEffectContext(FGameplayEffectContextHandle Handle);

	virtual UScriptStruct* GetScriptStruct() const override
	{
		return StaticStruct();
	}

	virtual FRPGGameplayEffectContext* Duplicate() const override
	{
		FRPGGameplayEffectContext* NewContext = new FRPGGameplayEffectContext();
		*NewContext = *this;

		if (GetHitResult())
		{
			NewContext->AddHitResult(*GetHitResult(), true);
		}

		return NewContext;
	}

	virtual bool NetSerialize(FArchive& Ar, UPackageMap* Map, bool& bOutSuccess) override;

private:
	
	UPROPERTY()
	bool bCriticalHit = false;
};

template<>
struct TStructOpsTypeTraits<FRPGGameplayEffectContext> : TStructOpsTypeTraitsBase2<FRPGGameplayEffectContext>
{
	enum
	{
		WithNetSerializer = true,
		WithCopy = true
	};
};

USTRUCT(BlueprintType)
struct FProjectileParams
{
	GENERATED_BODY()
	
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<AProjectileBase> ProjectileClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Projectile")
	TObjectPtr<UStaticMesh> ProjectileMesh;

	UPROPERTY(EditDefaultsOnly)
	float InitialSpeed = 1000.f;
	
	UPROPERTY(EditDefaultsOnly)
	float GravityScale = 1.f;

	UPROPERTY(EditDefaultsOnly)
	bool bShouldBounce = false;

	UPROPERTY(EditDefaultsOnly)
	float Bounciness = 0.6f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UCurveVector> Recoil;
	
};

USTRUCT(BlueprintType)
struct FAbilityCardParams
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	FText AbilityName = FText();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FText> LevelNames;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	TObjectPtr<UTexture2D> Icon = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<TObjectPtr<UTexture2D>> LevelIcons;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	FText AbilityDescription = FText();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FText> LevelDescriptions;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	int32 MaxLevel = 1.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	int32 AbilityValue = 1;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	bool bEquipment = false;

};

USTRUCT(BlueprintType)
struct FDamageEffectInfo
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite)
	TObjectPtr<AActor> AvatarActor = nullptr;

	UPROPERTY(BlueprintReadWrite)
	TSubclassOf<UGameplayEffect> DamageEffect;

	UPROPERTY(BlueprintReadWrite)
	TObjectPtr<UAbilitySystemComponent> SourceASC = nullptr;

	UPROPERTY(BlueprintReadWrite)
	TObjectPtr<UAbilitySystemComponent> TargetASC = nullptr;

	UPROPERTY(BlueprintReadWrite)
	float BaseDamage = 0.f;

	UPROPERTY(BlueprintReadWrite)
	float AbilityLevel = 1.f;
};
