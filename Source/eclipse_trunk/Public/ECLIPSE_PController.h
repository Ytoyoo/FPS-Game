// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "Structs/Inems/CoreTypes.h"
#include "ECLIPSE_PController.generated.h"

/**
 * 
 */
UCLASS()
class ECLIPSE_TRUNK_API AECLIPSE_PController : public APlayerController
{
	GENERATED_BODY()

public:

	AECLIPSE_PController();

protected:

	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

private:

	void OnPauseGame();
	void OnMatchStateChanged(EECLIPSEMatchState State);
	
};
