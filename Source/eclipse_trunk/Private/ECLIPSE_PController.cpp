// Fill out your copyright notice in the Description page of Project Settings.


#include "ECLIPSE_PController.h"
#include "ECLIPSE_GameMode.h"

AECLIPSE_PController::AECLIPSE_PController()
{

}

void AECLIPSE_PController::BeginPlay()
{
	Super::BeginPlay();

	if (GetWorld())
	{
		const auto GameMode = Cast<AECLIPSE_GameMode>(GetWorld()->GetAuthGameMode());
		if (GameMode)
		{
			GameMode->OnMatchStateChanged.AddUObject(this, &AECLIPSE_PController::OnMatchStateChanged);
		}
	}
}

void AECLIPSE_PController::OnMatchStateChanged(EECLIPSEMatchState State)
{
	if (State == EECLIPSEMatchState::InProgress)
	{
		SetInputMode(FInputModeGameOnly());
		bShowMouseCursor = false;
	}
	else
	{
		SetInputMode(FInputModeUIOnly());
		bShowMouseCursor = true;
	}
}

void AECLIPSE_PController::SetupInputComponent()
{
	Super::SetupInputComponent();
	if (!InputComponent) return;

	InputComponent->BindAction("PauseGame", IE_Pressed, this, &AECLIPSE_PController::OnPauseGame);
}

void AECLIPSE_PController::OnPauseGame()
{
	if (!GetWorld() || !GetWorld()->GetAuthGameMode()) return;

	GetWorld()->GetAuthGameMode()->SetPause(this);
}
