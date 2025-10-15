// Copyright Epic Games, Inc. All Rights Reserved.

#include "eclipse_trunkGameMode.h"
#include "eclipse_trunkHUD.h"
#include "eclipse_trunkCharacter.h"
#include "UObject/ConstructorHelpers.h"

Aeclipse_trunkGameMode::Aeclipse_trunkGameMode()
	: Super()
{
	// set default pawn class to our Blueprinted character
	/*static ConstructorHelpers::FClassFinder<APawn> PlayerPawnClassFinder(TEXT("/eclipse_trunk/FirstPersonCPP/Blueprints/FirstPersonCharacter"));
	DefaultPawnClass = PlayerPawnClassFinder.Class;*/

	// use our custom HUD class
	HUDClass = Aeclipse_trunkHUD::StaticClass();
}
