// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/ECLIPSE_InventoryComponent.h"
#include "Items/ItemBase.h"

// Sets default values for this component's properties
UECLIPSE_InventoryComponent::UECLIPSE_InventoryComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UECLIPSE_InventoryComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


UItemBase* UECLIPSE_InventoryComponent::FindMatchingItem(UItemBase* ItemIn) const
{
	if (ItemIn)
	{
		if (InventoryContents.Contains(ItemIn))
		{
			return ItemIn;
		}
	}
	return nullptr;
}

UItemBase* UECLIPSE_InventoryComponent::FindNextItemByID(UItemBase* ItemIn) const
{
	if (ItemIn)
	{
		if (const TArray<UItemBase*>::ElementType Result = *InventoryContents.FindByKey(ItemIn))
		{
			return Result;
		}
	}
	return nullptr;
}

UItemBase* UECLIPSE_InventoryComponent::FindNextPartialStack(UItemBase* ItemIn) const
{
	if (const TArray<UItemBase*>::ElementType* Result =
		InventoryContents.FindByPredicate(
			[&ItemIn](const UItemBase* InventoryItem)
			{
				return InventoryItem->ID == ItemIn->ID && !InventoryItem->IsFullItemStack();
			}
		))
	{
		return *Result;
	}
	return nullptr;
}

int32 UECLIPSE_InventoryComponent::CalculateWeightAddAmount(UItemBase* ItemIn, int32 RequesedAddAmount)
{
	const int32 WeightMaxAddAmount = FMath::FloorToInt((GetWeightCapacity() - InventoryTotalWeight) / ItemIn->GetItemSingleWight());
	if (WeightMaxAddAmount >= RequesedAddAmount)
	{
		return RequesedAddAmount;
	}
	return WeightMaxAddAmount;
}

int32 UECLIPSE_InventoryComponent::CalculateNumberForFullStack(UItemBase* StackableItem, int32 InitialRequestAddAmpunt)
{
	const int32 AddAmountToMakeFullStack = StackableItem->ItemNumericData.MaxStackSize - StackableItem->Quantity;

	return FMath::Min(InitialRequestAddAmpunt, AddAmountToMakeFullStack);
}

void UECLIPSE_InventoryComponent::RemoveSingleInstanceOfItem(UItemBase* ItemToRemove)
{
	InventoryContents.RemoveSingle(ItemToRemove);
	OnInventoryUpdated.Broadcast();
}

int32 UECLIPSE_InventoryComponent::RemoveAmountOfItem(UItemBase* ItemIn, int32 DesiredAmountToRemove)
{
	const int32 ActualAmountToRemove = FMath::Min(DesiredAmountToRemove, ItemIn->Quantity);

	ItemIn->SetQuantity(ItemIn->Quantity - ActualAmountToRemove);

	InventoryTotalWeight -= ActualAmountToRemove * ItemIn->GetItemSingleWight();

	OnInventoryUpdated.Broadcast();

	return ActualAmountToRemove;
}

void UECLIPSE_InventoryComponent::RemoveOneItem(UItemBase* ItemToRemove)
{
	if (ItemToRemove->Quantity == 1)
	{
		RemoveSingleInstanceOfItem(ItemToRemove);
		return;
	}


}

FText UECLIPSE_InventoryComponent::MedKitAmount() const
{

	for (auto content : InventoryContents)
	{
		if (content->ItemTextData.Name.EqualTo(FText::FromString("MedKit"))) return FText::AsNumber(content->Quantity);
	}

	return FText::AsNumber(0);
}

void UECLIPSE_InventoryComponent::SplitExistingStack(UItemBase* ItemIn, const int32 AmountToSplit)
{
	if (!(InventoryContents.Num() + 1 > InventorySlotsCapacity))
	{
		RemoveAmountOfItem(ItemIn, AmountToSplit);
		AddNewItem(ItemIn, AmountToSplit);
	}
}

FItemAddResult UECLIPSE_InventoryComponent::HandleNonStackableItems(UItemBase* ItemIn, int32 RequesedAddAmount)
{
	if (FMath::IsNearlyZero(ItemIn->GetItemSingleWight()) || ItemIn->GetItemSingleWight() < 0)
	{
		return FItemAddResult::AddedNone(FText::Format(
			FText::FromString("Could not add {0} to the inventory. Item has invalid weight value."), ItemIn->ItemTextData.Name));
	}

	//overflow
	if (InventoryTotalWeight + ItemIn->GetItemSingleWight() > GetWeightCapacity())
	{
		return FItemAddResult::AddedNone(FText::Format(
			FText::FromString("Could not add {0} to the inventory. Item would overflow weight limit."), ItemIn->ItemTextData.Name));
	}

	if (InventoryContents.Num() + 1 > InventorySlotsCapacity)
	{
		return FItemAddResult::AddedNone(FText::Format(
			FText::FromString("Could not add {0} to the inventory. All inventory slots sre full."), ItemIn->ItemTextData.Name));
	}

	AddNewItem(ItemIn, RequesedAddAmount);
	return FItemAddResult::AddedAll(RequesedAddAmount, FText::Format(
			FText::FromString("Successfully added {0} to the inventory."), ItemIn->ItemTextData.Name));
}

int32 UECLIPSE_InventoryComponent::HandleStackableItems(UItemBase* ItemIn, int32 RequesedAddAmount)
{
	if (RequesedAddAmount <= 0 || FMath::IsNearlyZero(ItemIn->GetItemStackWight()))
	{
		//
		return 0;
	}

	int32 AmountToDistribute = RequesedAddAmount;

	UItemBase* ExisitingItemStack = FindNextPartialStack(ItemIn);

	//distibute item stack over existing stacks
	while (ExisitingItemStack)
	{
		const int32 AmountToMakeFullStack = CalculateNumberForFullStack(ExisitingItemStack, AmountToDistribute);
		const int32 WeightLimitAddAmount = CalculateWeightAddAmount(ExisitingItemStack, AmountToMakeFullStack);

		if (WeightLimitAddAmount > 0)
		{
			ExisitingItemStack->SetQuantity(ExisitingItemStack->Quantity + WeightLimitAddAmount);
			InventoryTotalWeight += (ExisitingItemStack->GetItemSingleWight() * WeightLimitAddAmount);

			AmountToDistribute -= WeightLimitAddAmount;

			ItemIn->SetQuantity(AmountToDistribute);

			if (InventoryTotalWeight + ExisitingItemStack->GetItemSingleWight() > InventoryWeightCapacity)
			{
				OnInventoryUpdated.Broadcast();
				return RequesedAddAmount - AmountToDistribute;
			}

		}
		else if(WeightLimitAddAmount <= 0)
		{
			if (AmountToDistribute != RequesedAddAmount)
			{
				OnInventoryUpdated.Broadcast();
				return RequesedAddAmount - AmountToDistribute;
			}

			return 0;
		}

		if (AmountToDistribute <= 0)
		{
			OnInventoryUpdated.Broadcast();
			return RequesedAddAmount;
		}

		ExisitingItemStack = FindNextPartialStack(ItemIn);
	}

	//no more stacks found
	if (InventoryContents.Num() + 1 <= InventorySlotsCapacity)
	{
		const int32 WeightLimitAddAmount = CalculateWeightAddAmount(ItemIn, AmountToDistribute);

		if (WeightLimitAddAmount > 0)
		{
			if (WeightLimitAddAmount < AmountToDistribute)
			{
				AmountToDistribute -= WeightLimitAddAmount;
				ItemIn->SetQuantity(AmountToDistribute);

				AddNewItem(ItemIn->CreateItemCopy(), WeightLimitAddAmount);
				return RequesedAddAmount - AmountToDistribute;
			}

			AddNewItem(ItemIn, AmountToDistribute);
			return RequesedAddAmount;
		}

		return RequesedAddAmount - AmountToDistribute;
	}

	return 0;

}

FItemAddResult UECLIPSE_InventoryComponent::HandleAddItem(UItemBase* InputItem)
{
	if (GetOwner())
	{
		const int32 InitialRequestedAddAmount = InputItem->Quantity;

		if (!InputItem->ItemNumericData.bIsStackable)
		{
			return HandleNonStackableItems(InputItem, InitialRequestedAddAmount);
		}

		const int32 StackableAmountAdded = HandleStackableItems(InputItem, InitialRequestedAddAmount);

		if (StackableAmountAdded == InitialRequestedAddAmount)
		{
			return FItemAddResult::AddedAll(InitialRequestedAddAmount, FText::Format(FText::FromString(
				"Successfuly addad {0} {1} to the inventory."),
				InitialRequestedAddAmount, InputItem->ItemTextData.Name));
		}

		if (StackableAmountAdded < InitialRequestedAddAmount && StackableAmountAdded > 0)
		{
			return FItemAddResult::AddedPartial(StackableAmountAdded, FText::Format(FText::FromString(
				"Partial amount of {0} addad to the inventory. Number added = {1}"),
				InputItem->ItemTextData.Name, StackableAmountAdded));
		}

		if (StackableAmountAdded <= 0)
		{
			return FItemAddResult::AddedNone(FText::Format(
			FText::FromString("Could not add {0} to the inventory. Item has invalid weight value."), InputItem->ItemTextData.Name));
		}
	}

	check(false);
	return FItemAddResult::AddedNone(FText::FromString("TryAddItem fallthrough error. GetOwner() check somehol failed"));
}

void UECLIPSE_InventoryComponent::AddNewItem(UItemBase* Item, const int32 AmountToAdd)
{
	UItemBase* NewItem;

	if (Item->bIsCopy || Item->bIsPickup)
	{
		NewItem = Item;
		NewItem->ResetItemFlags();
	}
	else
	{
		NewItem = Item->CreateItemCopy();
	}

	NewItem->OwningInventory = this;
	NewItem->SetQuantity(AmountToAdd);

	InventoryContents.Add(NewItem);
	InventoryTotalWeight += NewItem->GetItemStackWight();

	OnInventoryUpdated.Broadcast();
}

