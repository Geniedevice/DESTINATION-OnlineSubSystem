// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ItemTypes.h"
#include "GameplayTagContainer.h"
#include "Net/Serialization/FastArraySerializer.h"
#include "Equipment/EquipmentTypes.h"
#include "Inventory/ItemTypeToTables.h"
#include "InventoryComponent.generated.h"

class UInventoryComponent;
class UItemTypeToTables;
class UEquipmentStatEffects;
class UEquipmentDefinition;

DECLARE_MULTICAST_DELEGATE_TwoParams(FEquipmentItemUsed, const TSubclassOf<UEquipmentDefinition>& /* Equipment Definition */, const FEquipmentEffectPackage& /* Stat Effects */);

USTRUCT(BlueprintType)
struct FRPGInventoryEntry : public FFastArraySerializerItem
{
	GENERATED_BODY()
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere)
	FGameplayTag ItemTag = FGameplayTag();

	UPROPERTY(BlueprintReadOnly)
	FText ItemName = FText();

	UPROPERTY(BlueprintReadOnly)
	int32 Quantity = 0;

	UPROPERTY(BlueprintReadOnly)
	int64 ItemID = 0;

	UPROPERTY(BlueprintReadOnly)
	FEquipmentEffectPackage EffectPackage = FEquipmentEffectPackage();

	bool IsValid() const
	{
		return ItemID != 0;
	}
};

DECLARE_MULTICAST_DELEGATE_OneParam(FDirtyInventoryItemSignature, const FRPGInventoryEntry& /* Dirty Item */);
DECLARE_MULTICAST_DELEGATE_OneParam(FInventoryItemRemovedSignature, const int64 /* ItemID */);

USTRUCT()
struct FRPGInventoryList : public FFastArraySerializer
{
	GENERATED_BODY()

	FRPGInventoryList() :
		OwnerComponent(nullptr)
	{ }

	FRPGInventoryList(UInventoryComponent* InComponent) :
		OwnerComponent(InComponent)
	{}

	FRPGInventoryEntry& TagAddItem(const FGameplayTag& ItemTag, int32 NumItems = 1);
	void AddItem(const FGameplayTag& ItemTag, int32 NumItems = 1);
	void RemoveItem(const FRPGInventoryEntry& InventoryEntry, int32 NumItems = 1);
	bool HasEnough(const FGameplayTag& ItemTag, int32 NumItems = 1);
	uint64 GenerateID();
	void SerStats(UEquipmentStatEffects* InStats);
	void RollForStats(const TSubclassOf<UEquipmentDefinition>& EquipmentDefinition, FRPGInventoryEntry* Entry);
	void AddUnEquippedItem(const FGameplayTag& ItemTag, const FEquipmentEffectPackage& EffectPackage);

	// FFastArraySerializer Contract
	void PreReplicatedRemove(const TArrayView<int32> RemovedIndices, int32 FinalSize);
	void PostReplicatedAdd(const TArrayView<int32> AddedIndices, int32 FinalSize);
	void PostReplicatedChange(const TArrayView<int32> ChangedIndices, int32 FinalSize);

	bool NetDeltaSerialize(FNetDeltaSerializeInfo& DeltaParms)
	{
		return FastArrayDeltaSerialize<FRPGInventoryEntry, FRPGInventoryList>(Entries, DeltaParms, *this);
	}

	FDirtyInventoryItemSignature DirtyItemDelegate;
	FInventoryItemRemovedSignature InventoryItemRemovedDelegate;
private:

	friend class UInventoryComponent;

	UPROPERTY()
	TArray<FRPGInventoryEntry> Entries;

	UPROPERTY(NotReplicated)
	TObjectPtr<UInventoryComponent> OwnerComponent;

	UPROPERTY(NotReplicated)
	uint64 LastAssignedId = 0;

	UPROPERTY(NotReplicated)
	TWeakObjectPtr<UEquipmentStatEffects> WeakStats;
};

template<>
struct TStructOpsTypeTraits<FRPGInventoryList> : TStructOpsTypeTraitsBase2<FRPGInventoryList>
{
	enum 
	{
		WithNetDeltaSerializer = true
	};
};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class MULTIPLAYERGAME_API UInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:	

	FEquipmentItemUsed EquipmentItemDelegate;

	UPROPERTY(BlueprintReadWrite)
	FGameplayTag EquipmentTag;

	UPROPERTY(Replicated)
	FRPGInventoryList InventoryList;

	UInventoryComponent();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable)
	void TagUseItem(const FGameplayTag& ItemTag, int32 NumItems = 1);

	UFUNCTION(BlueprintCallable)
	void AddItem(const FGameplayTag& ItemTag, int32 NumItems = 1);

	UFUNCTION(BlueprintCallable)
	void UseItem(const FRPGInventoryEntry& Entry, int32 NumItems);

	UFUNCTION(BlueprintPure)
	FMasterItemDefinition GetItemDefinitionByTag(const FGameplayTag& ItemTag) const;

	TArray<FRPGInventoryEntry> GetInventoryEntries();
	void AddUnEquippedItemEntry(const FGameplayTag& ItemTag, const FEquipmentEffectPackage& EffectPackage);

	UFUNCTION(BlueprintCallable)
	FGameplayTag GetItemTag(const FRPGInventoryEntry& Entry) const
	{
		return Entry.ItemTag;
	}

private:

	UPROPERTY(EditDefaultsOnly, Category = "Custom Values StatEffects")
	TObjectPtr<UEquipmentStatEffects> StatEffects;

	UPROPERTY(EditDefaultsOnly, Category = "Custom Values ItemDefinition")
	TObjectPtr<UItemTypeToTables> InventoryDefinitions;

	UFUNCTION(Server, Reliable)
	void ServerAddItem(const FGameplayTag& ItemTag, int32 NumItems);

	UFUNCTION(Server, Reliable)
	void ServerTagUseItem(const FGameplayTag& ItemTag, int32 NumItems);

	UFUNCTION(Server, Reliable, WithValidation)
	void ServerUseItem(const FRPGInventoryEntry& Entry, int32 NumItems);

	bool ServerUseItem_Validate(const FRPGInventoryEntry& Entry, int32 NumItems);

	UFUNCTION(Client, Reliable)
	void Client_EquipmentItemGiven(TSubclassOf<UEquipmentDefinition> EquipmentClass, const FEquipmentEffectPackage& Package);
};
