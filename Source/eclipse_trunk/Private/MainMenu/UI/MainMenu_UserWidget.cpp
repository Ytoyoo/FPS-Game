// Fill out your copyright notice in the Description page of Project Settings.


#include "MainMenu/UI/MainMenu_UserWidget.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "MainMenu/UI/LoadScreenWidget.h"
#include "TimerManager.h"
#include "Engine\LevelStreaming.h"

void UMainMenu_UserWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (StartGameButton)
	{
		StartGameButton->OnClicked.AddDynamic(this, &UMainMenu_UserWidget::OnStartGame);
	}
}

void UMainMenu_UserWidget::OnStartGame()
{
	LoadScreenWidget = CreateWidget<ULoadScreenWidget>(GetWorld(), LoadScreenWidgetClass);
	if (LoadScreenWidget)
	{
		LoadScreenWidget->AddToViewport();
	}

	const FName StartupLevelName = "Eclipce_MAP12";

}

