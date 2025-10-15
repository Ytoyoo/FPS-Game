// Fill out your copyright notice in the Description page of Project Settings.


#include "MainMenu/UI/MainMenu_HUD.h"
#include "Blueprint/UserWidget.h"

void AMainMenu_HUD::BeginPlay()
{
	Super::BeginPlay();

	if (MainMenuWidgetClass)
	{
		const auto MainMenuWidget = CreateWidget<UUserWidget>(GetWorld(), MainMenuWidgetClass);
		if (MainMenuWidget)
		{
			MainMenuWidget->AddToViewport();
		}
	}
}
