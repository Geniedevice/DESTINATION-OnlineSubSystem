// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/PlayerState/RPGPlayerState.h"
#include "AbilitySystem//RPGAbilitySystemComponent.h"
#include "AbilitySystem/AttributeSet/RPGAttributeSet.h"
#include "Net/UnrealNetwork.h"

ARPGPlayerState::ARPGPlayerState()
{
	NetUpdateFrequency = 100.f;
	MinNetUpdateFrequency = 66.f;

	RPGAbilitySystemComp = CreateDefaultSubobject<URPGAbilitySystemComponent>(TEXT("AbilitySystemComp"));
	RPGAbilitySystemComp->SetIsReplicated(true);
	RPGAbilitySystemComp->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);

	RPGAttributes = CreateDefaultSubobject<URPGAttributeSet>(TEXT("AttributeSet"));
}

UAbilitySystemComponent* ARPGPlayerState::GetAbilitySystemComponent() const
{
	return RPGAbilitySystemComp;
}

URPGAbilitySystemComponent* ARPGPlayerState::GetRPGAbilitySystemComponent() const
{
	return RPGAbilitySystemComp;
}

URPGAttributeSet* ARPGPlayerState::GetRPGAttributes() const
{
	return RPGAttributes;
}

void ARPGPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ARPGPlayerState, ProjectileInfo);
	DOREPLIFETIME(ARPGPlayerState, AbilityCardInfo);
	DOREPLIFETIME(ARPGPlayerState, ZombieKillCount);
	DOREPLIFETIME(ARPGPlayerState, TotalTime);
}
