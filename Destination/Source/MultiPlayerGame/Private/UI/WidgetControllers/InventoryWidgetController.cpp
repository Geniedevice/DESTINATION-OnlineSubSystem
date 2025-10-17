// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WidgetControllers/InventoryWidgetController.h"
#include "Inventory/InventoryComponent.h"
#include "Interfaces/InventoryInterface.h"

void UInventoryWidgetController::SetOwingActor(AActor* InOwner)
{
	OwningActor = InOwner;
}

void UInventoryWidgetController::BindCallbacksToDependencies()
{
	OwningInventory = IInventoryInterface::Execute_GetInventoryComponent(OwningActor);

	if (IsValid(OwningInventory))
	{
		OwningInventory->InventoryList.DirtyItemDelegate.AddLambda(
			[this](const FRPGInventoryEntry& DirtyItem)
			{
				FMasterItemDefinition Item = OwningInventory->GetItemDefinitionByTag(DirtyItem.ItemTag);
				Item.ItemQuantity = DirtyItem.Quantity;

				InventoryEntryDelegate.Broadcast(DirtyItem);
			}
		);

		OwningInventory->InventoryList.InventoryItemRemovedDelegate.AddLambda(
			[this](const int64 ItemID)
			{
				OnInventoryItemRemoved.Broadcast(ItemID);
			}
		);
	}
}

void UInventoryWidgetController::BroadcastInitialValues()
{
	if (IsValid(OwningInventory))
	{
		for (const FRPGInventoryEntry& Entry : OwningInventory->GetInventoryEntries())
		{
			FMasterItemDefinition Item = OwningInventory->GetItemDefinitionByTag(Entry.ItemTag);
			Item.ItemQuantity = Entry.Quantity;

			InventoryEntryDelegate.Broadcast(Entry);
		}
	}
}
