// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "Equipment/EquipmentTypes.h"
#include "Net/Serialization/FastArraySerializer.h"
#include "EquipmentManagerComponent.generated.h"

class UEquipmentInstance;
class UEquipmentDefinition;
class UEquipmentManagerComponent;
class URPGAbilitySystemComponent;

USTRUCT(BlueprintType)
struct FRPGEquipmentEntry : public FFastArraySerializerItem
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	int32 EntryID = INDEX_NONE; // 새 필드

	UPROPERTY(BlueprintReadOnly)
	FGameplayTag EntryTag = FGameplayTag();

	UPROPERTY(BlueprintReadOnly)
	FGameplayTag SlotTag = FGameplayTag();

	UPROPERTY(BlueprintReadOnly)
	FGameplayTag RarityTag = FGameplayTag();

	UPROPERTY(BlueprintReadOnly)
	FEquipmentEffectPackage EffectPackage = FEquipmentEffectPackage();

	UPROPERTY(NotReplicated)
	FEquipmentGrantedHandles GrantedHandles = FEquipmentGrantedHandles();

	bool HasStats() const
	{
		return !EffectPackage.StatEffects.IsEmpty();
	}

	bool HasAbility() const
	{
		return EffectPackage.Ability.AbilityTag.IsValid();
	}

private:

	friend UEquipmentManagerComponent;
	friend struct FRPGEquipmentList;

	UPROPERTY()
	TSubclassOf<UEquipmentDefinition> EquipmentDefinition = nullptr;

	UPROPERTY()
	TObjectPtr<UEquipmentInstance> Instance = nullptr;
};

DECLARE_MULTICAST_DELEGATE_OneParam(FEquipmentEntrySignature, const FRPGEquipmentEntry& /* Equipment Entry */);
DECLARE_MULTICAST_DELEGATE_OneParam(FOnUnEquippedEntry, const FRPGEquipmentEntry& /* UnEquipped Entry */);

USTRUCT()
struct FRPGEquipmentList : public FFastArraySerializer
{
	GENERATED_BODY()

	FRPGEquipmentList() :
	OwnerComponent(nullptr)
	{}

	FRPGEquipmentList(UActorComponent* InComponent) :
		OwnerComponent(InComponent)
	{}

	URPGAbilitySystemComponent* GetAbilitySystemComponent();
	void AddEquipmentStats(FRPGEquipmentEntry* Entry);
	void RemoveEquipmentStats(FRPGEquipmentEntry* Entry);
	void AddEquipmentAbility(FRPGEquipmentEntry* Entry);
	void RemoveEquipmentAbility(FRPGEquipmentEntry* Entry);
	UEquipmentInstance* AddEntry(const TSubclassOf<UEquipmentDefinition>& EquipmentDefinition, const FEquipmentEffectPackage& EffectPackage);
	void RemoveEntry(UEquipmentInstance* EquipmentInstance);

	//FFastArraySerializer Context
	void PreReplicatedRemove(const TArrayView<int32> RemovedIndices, int32 FinalSize);
	void PostReplicatedAdd(const TArrayView<int32> AddedIndices, int32 FinalSize);
	void PostReplicatedChange(const TArrayView<int32> ChangedIndices, int32 FinalSize);

	bool NetDeltaSerialize(FNetDeltaSerializeInfo& DeltaParms)
	{
		return FastArrayDeltaSerialize<FRPGEquipmentEntry, FRPGEquipmentList>(Entries, DeltaParms, *this);
	}

	FEquipmentEntrySignature EquipmentEntryDelegate;
	FOnUnEquippedEntry UnEquippedEntryDelegate;

	// FRPGEquipmentList 안에 추가
	FRPGEquipmentEntry* FindEntryByReplicationID(int32 InReplicationID)
	{
		for (FRPGEquipmentEntry& Entry : Entries)
		{
			if (Entry.ReplicationID == InReplicationID)
			{
				return &Entry;
			}
		}
		return nullptr; // 못 찾으면 nullptr
	}

	FRPGEquipmentEntry* FindEntryByTag(FGameplayTag InTag)
	{
		for (FRPGEquipmentEntry& Entry : Entries)
		{
			if (Entry.EntryTag == InTag)
			{
				return &Entry;
			}
		}
		return nullptr;
	}

private:

	UPROPERTY()
	TArray<FRPGEquipmentEntry> Entries;

	UPROPERTY()
	TObjectPtr<UActorComponent> OwnerComponent;
};

template<>
struct TStructOpsTypeTraits<FRPGEquipmentList> : TStructOpsTypeTraitsBase2<FRPGEquipmentList>
{
	enum
	{
		WithNetDeltaSerializer = true
	};
};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class MULTIPLAYERGAME_API UEquipmentManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	
	UPROPERTY(Replicated)
	FRPGEquipmentList EquipmentList;

	UEquipmentManagerComponent();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	void EquipItem(const TSubclassOf<UEquipmentDefinition>& EquipmentDefinition, const FEquipmentEffectPackage& EffectPackage);
	void UnEquipItem(UEquipmentInstance* EquipmentInstance);

private:

	UFUNCTION(Server, Reliable)
	void ServerEquipItem(TSubclassOf<UEquipmentDefinition> EquipmentDefinition, const FEquipmentEffectPackage& EffectPackage);

	UFUNCTION(Server, Reliable)
	void ServerUnEquipItem(UEquipmentInstance* EquipmentInstance);

};
