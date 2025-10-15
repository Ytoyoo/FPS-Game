// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Inventory/InventoryItemSlot.h"

#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"
#include "Components/Border.h"
#include "Components/Image.h"

#include "Items/ItemBase.h"

#include "UI/Inventory/DragItemVisual.h"
#include "UI/Inventory/ItemDragDropOperation.h"
#include "UI/Inventory/InventoryToolTip.h"
#include "UI/Inventory/InventoryItemSlot.h"

#include "Components/ECLIPSE_InventoryComponent.h"
#include "EclipseCharacter.h"

void UInventoryItemSlot::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	if (ToolTipClass)
	{
		UInventoryToolTip* ToolTip = CreateWidget<UInventoryToolTip>(this, ToolTipClass);
		ToolTip->InventoeySlotBeingHovered = this;
		SetToolTip(ToolTip);
	}

	if (AEclipseCharacter* PlayerCharacter = Cast<AEclipseCharacter>(GetOwningPlayerPawn()))
    {
        // Получаем компонент инвентаря у игрока
        InventoryComponent = PlayerCharacter->FindComponentByClass<UECLIPSE_InventoryComponent>();
        if (InventoryComponent)
        {
            UE_LOG(LogTemp, Log, TEXT("Inventory component found and linked in widget"));
        }
        else
        {
            UE_LOG(LogTemp, Warning, TEXT("Inventory component not found on player"));
        }
    }

	bIsMouseOnWidget = false;
}

void UInventoryItemSlot::NativeConstruct()
{
	Super::NativeConstruct();

	if (ItemReference)
	{
		switch (ItemReference->ItemQuality)
		{
		case EItemQuality::Shoddy:
			ItemBorder->SetBrushColor(FLinearColor::Gray);
			break;
		case EItemQuality::Common:
			ItemBorder->SetBrushColor(FLinearColor::White);
			break;
		case EItemQuality::Quality:
			ItemBorder->SetBrushColor(FLinearColor::Green);
			break;
		case EItemQuality::Masterwork:
			ItemBorder->SetBrushColor(FLinearColor::Blue);
			break;
		case EItemQuality::Grandmaster:
			ItemBorder->SetBrushColor(FLinearColor(100.f, 65.f, 0.f, 1.f));
			break;
		default:
			break;
		}

		ItemIcon->SetBrushFromTexture(ItemReference->ItemAssetData.Icon);

		if (ItemReference->ItemNumericData.bIsStackable)
		{
			ItemQuantity->SetText(FText::AsNumber(ItemReference->Quantity));
		}
		else
		{
			ItemQuantity->SetVisibility(ESlateVisibility::Collapsed);
		}
	}
}

FReply UInventoryItemSlot::NativeOnMouseButtonDown(const FGeometry& InGeomerty, const FPointerEvent& InMouseEvent)
{
	FReply Reply = Super::NativeOnMouseButtonDown(InGeomerty, InMouseEvent);

	if (InMouseEvent.GetEffectingButton() == EKeys::LeftMouseButton)
	{
		return Reply.Handled().DetectDrag(TakeWidget(), EKeys::LeftMouseButton);
	}

	//some wrang

	return Reply.Unhandled();
}

void UInventoryItemSlot::NativeOnMouseLeave(const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseLeave(InMouseEvent);

	bIsMouseOnWidget = false;
}

void UInventoryItemSlot::NativeOnDragDetected(const FGeometry& InGeomerty, const FPointerEvent& InMouseEvent, UDragDropOperation*& OutOperation)
{
	Super::NativeOnDragDetected(InGeomerty, InMouseEvent, OutOperation);

	if (DragItemVisualClass)
	{
		UDragItemVisual* DragVisual = CreateWidget<UDragItemVisual>(this, DragItemVisualClass);
		DragVisual->ItemIcon->SetBrushFromTexture(ItemReference->ItemAssetData.Icon);
		DragVisual->ItemBorder->SetBrushColor(FLinearColor::White);

		ItemReference->ItemNumericData.bIsStackable
			? DragVisual->ItemQuantity->SetText(FText::AsNumber(ItemReference->Quantity))
			: DragVisual->ItemQuantity->SetVisibility(ESlateVisibility::Collapsed);

		UItemDragDropOperation* DragItemOperation = NewObject<UItemDragDropOperation>();
		DragItemOperation->SourceItem = ItemReference;
		DragItemOperation->SourceInventory = ItemReference->OwningInventory;

		DragItemOperation->DefaultDragVisual = DragVisual;
		DragItemOperation->Pivot = EDragPivot::TopLeft;

		OutOperation = DragItemOperation;
	}
}

bool UInventoryItemSlot::NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	return Super::NativeOnDrop(InGeometry, InDragDropEvent, InOperation);
}

void UInventoryItemSlot::NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseEnter(InGeometry, InMouseEvent);

	bIsMouseOnWidget = true;
}

FReply UInventoryItemSlot::NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	FReply Reply = Super::NativeOnMouseButtonUp(InGeometry, InMouseEvent);

	if (InMouseEvent.GetEffectingButton() == EKeys::RightMouseButton)
	{
		if (!ItemReference) return Reply.Unhandled();

		if (ItemReference->ItemType == EItemType::Consumable)
		{
			InventoryComponent->RemoveAmountOfItem(ItemReference, 1);

			if (AEclipseCharacter* PlayerCharacter = Cast<AEclipseCharacter>(GetOwningPlayerPawn()))
			{
				ItemReference->Use(PlayerCharacter);
				ItemQuantity->SetText(FText::AsNumber(ItemReference->Quantity));
			}
			

			OnInventoryUpdated.Broadcast();
			UE_LOG(LogTemp, Log, TEXT("Use item: %s"), *ItemReference->ItemTextData.Name.ToString());
		}

		return Reply.Handled();
	}

	return Reply.Unhandled();
}
