// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/DragDropOperation.h"
#include "ItemDragDropOperation.generated.h"

class UItemBase;
class UECLIPSE_InventoryComponent;

UCLASS()
class ECLIPSE_TRUNK_API UItemDragDropOperation : public UDragDropOperation
{
	GENERATED_BODY()

public:

	UPROPERTY()
	UItemBase* SourceItem;

	UPROPERTY()
	UECLIPSE_InventoryComponent* SourceInventory;
	
};
