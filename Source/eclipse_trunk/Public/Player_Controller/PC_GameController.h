// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "PC_GameController.generated.h"

/**
 * 
 */
UCLASS()
class ECLIPSE_TRUNK_API APC_GameController : public APlayerController
{
	GENERATED_BODY()
	
private:

//=============================================================================================================
// VARIABLES
//=============================================================================================================



//=============================================================================================================
// FUNCTIONS
//=============================================================================================================

	void MoveForward(float Val);
	void MoveRight(float Val);

	void TurnAtRate(float Rate);
	void LookUpAtRate(float Rate);

	UFUNCTION(BlueprintCallable)
	void ShowMouse_And_IUOnly();

	UFUNCTION(BlueprintCallable)
	void ShowMouse_And_GameOnly();
};
