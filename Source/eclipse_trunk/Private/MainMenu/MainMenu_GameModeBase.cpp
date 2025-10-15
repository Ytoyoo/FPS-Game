// Fill out your copyright notice in the Description page of Project Settings.


#include "MainMenu/MainMenu_GameModeBase.h"
#include "MainMenu/MainMenu_PlayerController.h"
#include "MainMenu/UI/MainMenu_HUD.h"

AMainMenu_GameModeBase::AMainMenu_GameModeBase()
{
	PlayerControllerClass = AMainMenu_PlayerController::StaticClass();
	HUDClass = AMainMenu_HUD::StaticClass();
}
