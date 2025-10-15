// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Structs/Inems/CoreTypes.h"
#include "ECLIPSE_GameMode.generated.h"

/**
 * 
 */
UCLASS()
class ECLIPSE_TRUNK_API AECLIPSE_GameMode : public AGameModeBase
{
	GENERATED_BODY()

public:

	AECLIPSE_GameMode();
	
	FOnMatchStateChanged OnMatchStateChanged;

	virtual void StartPlay() override;

	virtual bool SetPause(APlayerController* PC, FCanUnpause CanUnpauseDelegate = FCanUnpause()) override;
	virtual bool ClearPause() override;

private:

	EECLIPSEMatchState MatchState = EECLIPSEMatchState::WaitingToStart;

	void SetMatchState(EECLIPSEMatchState State);
};
