// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Inventory/InventoryPanel.h"

#include "EclipseCharacter.h"
#include "Components/ECLIPSE_InventoryComponent.h"

#include "UI/Inventory/InventoryPanel.h"
#include "UI/Inventory/InventoryItemSlot.h"
#include "UI/Inventory/ItemDragDropOperation.h"

#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"
#include "Components/WrapBox.h"
#include "Items/ItemBase.h"

void UInventoryPanel::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	PlayerCharacter = Cast<AEclipseCharacter>(GetOwningPlayerPawn());
	if (PlayerCharacter)
	{
		InventoryReference = PlayerCharacter->GetInventory();
		if (InventoryReference)
		{
			InventoryReference->OnInventoryUpdated.AddUObject(this, &UInventoryPanel::RefreshInventory);
			SetInfoText();
		}
	}
}

void UInventoryPanel::RefreshInventory()
{
	if (InventoryReference && InventorySlotClass)
	{
		InventoryPanel->ClearChildren();
		for (UItemBase* const& InventoryItem : InventoryReference->GetInventoryContents())
		{
			UInventoryItemSlot* ItemSlot = CreateWidget<UInventoryItemSlot>(this, InventorySlotClass);
			ItemSlot->SetItemReference(InventoryItem);

			//ItemSlot->GetItemQuantity()->SetText(FText::AsNumber(InventoryItem->Quantity));

			InventoryPanel->AddChildToWrapBox(ItemSlot);
		}

		SetInfoText();
	}
}

void UInventoryPanel::SetInfoText() const
{

	const FString WeightInfoString = 
		{ "Weight: " + 
		FString::SanitizeFloat(InventoryReference->GetInventoryTotalWeight()) + "/" +
		FString::SanitizeFloat(InventoryReference->GetWeightCapacity()) };

	WeightInfo->SetText(FText::FromString(WeightInfoString));

	const FString CapacityInfoString = 
		{ "Capacity: " + 
		FString::FromInt(InventoryReference->GetInventoryContents().Num()) + "/" +
		FString::FromInt(InventoryReference->GetSlotCapacity()) };

	CapacityInfo->SetText(FText::FromString(CapacityInfoString));
}

bool UInventoryPanel::NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	const UItemDragDropOperation* ItemDragDrop = Cast<UItemDragDropOperation>(InOperation);

	if (ItemDragDrop->SourceItem && InventoryReference)
	{
		UE_LOG(LogTemp, Warning, TEXT("Detected an item drop on InventoryPanel"));

		return true;
	}

	return false;
}
