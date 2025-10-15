// Fill out your copyright notice in the Description page of Project Settings.


#include "ECLIPSE_GameMode.h"

AECLIPSE_GameMode::AECLIPSE_GameMode()
{

}

void AECLIPSE_GameMode::StartPlay()
{
	Super::StartPlay();

	SetMatchState(EECLIPSEMatchState::InProgress);
}

void AECLIPSE_GameMode::SetMatchState(EECLIPSEMatchState State)
{
	if (MatchState == State) return;

	MatchState = State;
	OnMatchStateChanged.Broadcast(MatchState);
}

bool AECLIPSE_GameMode::SetPause(APlayerController* PC, FCanUnpause CanUnpauseDelegate)
{
	const auto PauseSet = Super::SetPause(PC, CanUnpauseDelegate);

	if (PauseSet)
	{
		SetMatchState(EECLIPSEMatchState::Pause);
	}

	return PauseSet;
}

bool AECLIPSE_GameMode::ClearPause()
{
	const auto PauseCleared = Super::ClearPause();

	if (PauseCleared)
	{
		SetMatchState(EECLIPSEMatchState::InProgress);
	}

	return PauseCleared;
}
