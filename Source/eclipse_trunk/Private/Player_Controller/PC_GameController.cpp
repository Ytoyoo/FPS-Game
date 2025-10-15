// Fill out your copyright notice in the Description page of Project Settings.


#include "Player_Controller/PC_GameController.h"

void APC_GameController::MoveForward(float Val)
{
}

void APC_GameController::MoveRight(float Val)
{
}

void APC_GameController::TurnAtRate(float Rate)
{
	
}

void APC_GameController::LookUpAtRate(float Rate)
{
	
}


void APC_GameController::ShowMouse_And_IUOnly()
{
	bShowMouseCursor = true;

	FInputModeUIOnly Mode;
	Mode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
}

void APC_GameController::ShowMouse_And_GameOnly()
{

	bShowMouseCursor = false;

	FInputModeGameOnly GameMode;
	GameMode.SetConsumeCaptureMouseDown(false);
}