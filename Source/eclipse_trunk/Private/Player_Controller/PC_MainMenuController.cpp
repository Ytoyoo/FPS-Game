// Fill out your copyright notice in the Description page of Project Settings.


#include "Player_Controller/PC_MainMenuController.h"

void APC_MainMenuController::ShowMouse_And_IUOnly()
{
	bShowMouseCursor = true;

	FInputModeUIOnly Mode;
	Mode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);	
	
}

void APC_MainMenuController::ShowMouse_And_GameOnly()
{

	bShowMouseCursor = false;

	FInputModeGameOnly GameMode;
	GameMode.SetConsumeCaptureMouseDown(false);
}

