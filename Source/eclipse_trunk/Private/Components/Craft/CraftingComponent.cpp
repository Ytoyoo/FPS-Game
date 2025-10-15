#include "Components/Craft/CraftingComponent.h"
#include "Components/ECLIPSE_InventoryComponent.h"
#include "EclipseCharacter.h"
#include "Items/ItemBase.h"
#include "Engine/Engine.h"

bool UCraftingComponent::CraftItemByName(FName recipe_row_name)
{
    if (!recipe_data_table)
    {
        UE_LOG(LogTemp, Warning, TEXT("CraftItemByName: recipe_data_table null"));
        return false;
    }
    static const FString context_string(TEXT("CraftingRecipeContext"));
    FCraftingRecipe* recipe = recipe_data_table->FindRow<FCraftingRecipe>(recipe_row_name, context_string);
    if (!recipe)
    {
        UE_LOG(LogTemp, Warning, TEXT("CraftItemByName: recipe %s not found"), *recipe_row_name.ToString());
        return false;
    }
    if (!HasRequiredResources(*recipe))
    {
        UE_LOG(LogTemp, Warning, TEXT("CraftItemByName: insufficient resources for %s"), *recipe->recipe_name.ToString());
        return false;
    }
    if (!ConsumeResources(*recipe))
    {
        UE_LOG(LogTemp, Warning, TEXT("CraftItemByName: failed to consume resources for %s"), *recipe->recipe_name.ToString());
        return false;
    }
    UItemBase* new_item = CreateItemFromData(recipe->output_item_id);
    if (new_item)
    {
        UECLIPSE_InventoryComponent* inventory = Cast<UECLIPSE_InventoryComponent>(Cast<AEclipseCharacter>(GetWorld()->GetFirstPlayerController()->GetPawn()));

        new_item->SetQuantity(recipe->output_quantity);
        FItemAddResult add_res = inventory->HandleAddItem(new_item);
        if (add_res.OperationResult == EItemAddResult::IAR_AllItemAdded)
        {
            UE_LOG(LogTemp, Log, TEXT("CraftItemByName: %s crafted successfully"), *recipe->recipe_name.ToString());
            return true;
        }
        UE_LOG(LogTemp, Warning, TEXT("CraftItemByName: failed to add crafted item %s to inventory"), *recipe->recipe_name.ToString());
    }
    return false;
}

bool UCraftingComponent::HasRequiredResources(const FCraftingRecipe& recipe) const
{
    for (const FCraftingIngredient& ingredient : recipe.ingredients)
    {
        if (GetTotalResourceAmount(ingredient) < ingredient.required_amount)
        {
            return false;
        }
    }
    return true;
}

int32 UCraftingComponent::GetTotalResourceAmount(const FCraftingIngredient& ingredient) const
{
    UECLIPSE_InventoryComponent* inventory = Cast<UECLIPSE_InventoryComponent>(Cast<AEclipseCharacter>(GetWorld()->GetFirstPlayerController()->GetPawn()));

    if (!inventory)
    {
        UE_LOG(LogTemp, Warning, TEXT("Inventory is null"));
    }
    int32 total_amount = 0;
    TArray<UItemBase*> inv_items = inventory->GetInventoryContents();
    for (UItemBase* item : inv_items)
    {
        if (item && IsValidCraftingResource(item, ingredient))
        {
            total_amount += item->Quantity;
        }
    }
    return total_amount;
}

bool UCraftingComponent::ConsumeResources(const FCraftingRecipe& recipe)
{
    UECLIPSE_InventoryComponent* inventory = Cast<UECLIPSE_InventoryComponent>(Cast<AEclipseCharacter>(GetWorld()->GetFirstPlayerController()->GetPawn()));

    for (const FCraftingIngredient& ingredient : recipe.ingredients)
    {
        int32 remaining_needed = ingredient.required_amount;
        TArray<UItemBase*> inv_items = inventory->GetInventoryContents();
        for (UItemBase* item : inv_items)
        {
            if (item && IsValidCraftingResource(item, ingredient))
            {
                if (item->Quantity >= remaining_needed)
                {
                    inventory->RemoveAmountOfItem(item, remaining_needed);
                    remaining_needed = 0;
                    break;
                }
                else
                {
                    int32 amount_removed = item->Quantity;
                    inventory->RemoveAmountOfItem(item, amount_removed);
                    remaining_needed -= amount_removed;
                }
            }
        }
        if (remaining_needed > 0)
        {
            UE_LOG(LogTemp, Warning, TEXT("ConsumeResources: insufficient resources"));
            return false;
        }
    }
    return true;
}

bool UCraftingComponent::IsValidCraftingResource(const UItemBase* item, const FCraftingIngredient& ingredient) const
{
    if (GetItemCategory(item) != ingredient.resource_category)
    {
        return false;
    }
    if (static_cast<uint8>(item->ItemQuality) < static_cast<uint8>(ingredient.minimum_quality))
    {
        return false;
    }
    return true;
}

UItemBase* UCraftingComponent::CreateItemFromData(FName item_id)
{
    UItemBase* new_item = NewObject<UItemBase>(this);
    new_item->ID = item_id;
    return new_item;
}

EResourceCategory UCraftingComponent::GetItemCategory(const UItemBase* item) const
{
    // Здесь мы определяем категорию ресурса на основе типа предмета или других данных
    // Для примера используем простой маппинг типов на категории, его можно расширить
    switch (item->ItemType)
    {
    case EItemType::Armor:
    case EItemType::Weapon:
    case EItemType::Shield:
        return EResourceCategory::Metal;
    case EItemType::Consumable:
    case EItemType::Quest:
    case EItemType::Mundane:
        return EResourceCategory::BondingMaterials;
    default:
        return EResourceCategory::Metal;  // По умолчанию считаем, что это металл
    }
}