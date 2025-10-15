// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Data/CraftingRecipe.h"
#include "CraftingComponent.generated.h"

class UItemBase;

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class ECLIPSE_TRUNK_API UCraftingComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Crafting")
    UDataTable* recipe_data_table;

    UFUNCTION(BlueprintCallable, Category = "Crafting")
    bool CraftItemByName(FName recipe_row_name);

protected:
    bool HasRequiredResources(const FCraftingRecipe& recipe) const;
    bool ConsumeResources(const FCraftingRecipe& recipe);
    int32 GetTotalResourceAmount(const FCraftingIngredient& ingredient) const;
    bool IsValidCraftingResource(const UItemBase* item, const FCraftingIngredient& ingredient) const;
    UItemBase* CreateItemFromData(FName item_id);
    EResourceCategory GetItemCategory(const UItemBase* item) const;
};
