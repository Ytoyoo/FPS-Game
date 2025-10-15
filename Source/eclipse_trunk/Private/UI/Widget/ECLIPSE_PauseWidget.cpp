// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Widget/ECLIPSE_PauseWidget.h"
#include "GameFramework/GameModeBase.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "MainMenu/UI/LoadScreenWidget.h"
#include "SaveGame/ECLIPSE_SaveGame.h"
#include "EclipseCharacter.h"

bool UECLIPSE_PauseWidget::Initialize()
{
	const auto InitStatus = Super::Initialize();

	if (ClearPauseButton)
	{
		ClearPauseButton->OnClicked.AddDynamic(this, &UECLIPSE_PauseWidget::OnClearPause);
	}

	if (GoToMainMenuButton)
	{
		GoToMainMenuButton->OnClicked.AddDynamic(this, &UECLIPSE_PauseWidget::OnGoToMainMenu);
	}

	if (LoadSaveButton)
	{
		LoadSaveButton->OnClicked.AddDynamic(this, &UECLIPSE_PauseWidget::OnLoadSave);
	}

	if (SaveGameButton)
	{
		SaveGameButton->OnClicked.AddDynamic(this, &UECLIPSE_PauseWidget::OnSaveGame);
	}

	return InitStatus;
}

void UECLIPSE_PauseWidget::OnClearPause()
{
	if (!GetWorld() || !GetWorld()->GetAuthGameMode()) return;

	GetWorld()->GetAuthGameMode()->ClearPause();
}

void UECLIPSE_PauseWidget::OnGoToMainMenu()
{
	const FName StartupLevelName = "MainMenu";
	UGameplayStatics::OpenLevel(this, StartupLevelName);
}

void UECLIPSE_PauseWidget::OnLoadSave()
{
	LoadScreenWidget = CreateWidget<ULoadScreenWidget>(GetWorld(), LoadScreenWidgetClass);
	if (LoadScreenWidget)
	{
		LoadScreenWidget->AddToViewport();
	}

	if (UGameplayStatics::DoesSaveGameExist(TEXT("SaveGame"), 0))
	{
		if (SaveGameObj)
		{
			FVector LoadedLocation = SaveGameObj->SG_PlayerLocation;
			LoadedLocation.Z += 15;

			AEclipseCharacter* Player = Cast<AEclipseCharacter>(GetWorld()->GetFirstPlayerController()->GetPawn());
			if (!Player) return;

			Player->SetActorLocation(LoadedLocation);
		}	
	}

	OnClearPause();
}

void UECLIPSE_PauseWidget::OnSaveGame()
{
	SaveGameObj = Cast<UECLIPSE_SaveGame>(UGameplayStatics::CreateSaveGameObject(UECLIPSE_SaveGame::StaticClass()));
	AEclipseCharacter* Player = Cast<AEclipseCharacter>(GetWorld()->GetFirstPlayerController()->GetPawn());

	if (!SaveGameObj || !Player) return;

	SaveGameObj->SG_PlayerLocation = Player->GetActorLocation();

	UGameplayStatics::SaveGameToSlot(SaveGameObj, TEXT("SaveGame"), 0);
}
