// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "ECLIPSE_SaveGame.generated.h"

/**
 * 
 */
UCLASS()
class ECLIPSE_TRUNK_API UECLIPSE_SaveGame : public USaveGame
{
	GENERATED_BODY()
	
public:

	FVector SG_PlayerLocation;
};
