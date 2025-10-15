// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "InventoryItemDataStruct.h"
#include "CraftingRecipe.generated.h"

UENUM(BlueprintType)
enum class EResourceCategory : uint8
{
    Metal UMETA(DisplayName = "Metal"),
    BondingMaterials UMETA(DisplayName = "Bonding Materials")
};

USTRUCT(BlueprintType)
struct FCraftingIngredient
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Crafting")
    EResourceCategory resource_category;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Crafting")
    int32 required_amount;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Crafting")
    EItemQuality minimum_quality;
};

USTRUCT(BlueprintType)
struct FCraftingRecipe : public FTableRowBase
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Crafting")
    FName recipe_name;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Crafting")
    FName output_item_id;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Crafting")
    int32 output_quantity;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Crafting")
    TArray<FCraftingIngredient> ingredients;
};