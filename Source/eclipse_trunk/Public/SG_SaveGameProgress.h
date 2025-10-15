// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "Structs/Save/SaveGameToSlotStructs.h"
#include "SG_SaveGameProgress.generated.h"


/**
 * 
 */
UCLASS(BlueprintType)
class ECLIPSE_TRUNK_API USG_SaveGameProgress : public USaveGame
{
	GENERATED_BODY()
	

public:

	UPROPERTY(BlueprintReadWrite)
	TArray <FSaveGameToSlotStructs> Array_SaveGameToSlot = {};
	UPROPERTY(BlueprintReadWrite)
	TMap <int32, FSaveGameToSlotStructs> Map_SaveGameToSlot;
};
