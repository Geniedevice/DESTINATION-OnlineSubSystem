// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/CharacterBase.h"

ACharacterBase::ACharacterBase()
{
	PrimaryActorTick.bCanEverTick = true;
	Dead = false;
}

void ACharacterBase::BeginPlay()
{
	Super::BeginPlay();
	
}

void ACharacterBase::InitAbilityActorInfo()
{
	//Intentionally left blank for now
}

void ACharacterBase::BindCallbacksToDependncies()
{
	//Intentionally left blank for now
}

void ACharacterBase::InitClassDefaults()
{
	//Intentionally left blank for now
}

void ACharacterBase::BroadcastInitialValues()
{
	//Intentionally left blank for now
}


