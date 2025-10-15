
#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "ItemDataStructs.generated.h"

USTRUCT(BlueprintType)
struct ECLIPSE_TRUNK_API FItemDataStructs : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category = "ItemType")
	FName ID;
	UPROPERTY(BlueprintReadWrite, Category = "ItemType")
	FText Name;
	UPROPERTY(BlueprintReadWrite, Category = "ItemType")
	FText Description;

	FItemDataStructs();
	~FItemDataStructs();
};