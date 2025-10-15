// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/ECLIPSE_HUD.h"

#include "ECLIPSE_GameMode.h"
#include "Engine/Canvas.h"
#include "Blueprint/UserWidget.h"
#include "UI/Interaction/InteractionWidget.h"
#include "UI/MainMenu.h"
#include "ECLIPSE_PController.h"

AECLIPSE_HUD::AECLIPSE_HUD()
{
}

void AECLIPSE_HUD::BeginPlay()
{
	Super::BeginPlay();

	if (MainMenuClass)
	{
		MainMenuWidget = CreateWidget<UMainMenu>(GetWorld(), MainMenuClass);
		MainMenuWidget->AddToViewport(1);
		MainMenuWidget->SetVisibility(ESlateVisibility::Collapsed);
	}

	if (InteractionWidgetClass)
	{
		InteractionWidget = CreateWidget<UInteractionWidget>(GetWorld(), InteractionWidgetClass);
		InteractionWidget->AddToViewport();
		InteractionWidget->SetVisibility(ESlateVisibility::Collapsed);
	}

	GameWidgets.Add(EECLIPSEMatchState::InProgress, CreateWidget<UUserWidget>(GetWorld(), PlayerHUDWidgetClass));
	GameWidgets.Add(EECLIPSEMatchState::Pause, CreateWidget<UUserWidget>(GetWorld(), PauseWidgetClass));

	for (auto GameWidgetPair : GameWidgets)
	{
		const auto GameWidget = GameWidgetPair.Value;
		if (!GameWidget) continue;

		GameWidget->AddToViewport();
		GameWidget->SetVisibility(ESlateVisibility::Hidden);
	}

	if (GetWorld())
	{
		const auto GameMode = Cast<AECLIPSE_GameMode>(GetWorld()->GetAuthGameMode());
		if (GameMode)
		{
			GameMode->OnMatchStateChanged.AddUObject(this, &AECLIPSE_HUD::OnMatchStateChanged);
		}
	}

}

void AECLIPSE_HUD::DisplayMenu()
{
	if (MainMenuWidget)
	{
		bIsMenuVisible = true;
		MainMenuWidget->SetVisibility(ESlateVisibility::Visible);
	}
}

void AECLIPSE_HUD::HideMenu()
{
	if (MainMenuWidget)
	{
		bIsMenuVisible = false;
		MainMenuWidget->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void AECLIPSE_HUD::ToggleMenu()
{
	if (bIsMenuVisible)
	{
		HideMenu();

		GetOwningPlayerController()->SetInputMode(FInputModeGameOnly());
		GetOwningPlayerController()->SetShowMouseCursor(false);
	}
	else
	{
		DisplayMenu();

		GetOwningPlayerController()->SetInputMode(FInputModeGameAndUI());
		GetOwningPlayerController()->SetShowMouseCursor(true);
	}

}

void AECLIPSE_HUD::ShowInteractionWidget()
{
	if (InteractionWidget)
	{
		InteractionWidget->SetVisibility(ESlateVisibility::Visible);
	}
}

void AECLIPSE_HUD::HideInteractionWidget()
{
	if (InteractionWidget)
	{
		InteractionWidget->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void AECLIPSE_HUD::UpdateInteractionWidget(const FInteractableData* InteractebleData) const
{
	if (InteractionWidget != nullptr)
	{
		if (InteractionWidget->GetVisibility() == ESlateVisibility::Collapsed)
		{
			InteractionWidget->SetVisibility(ESlateVisibility::Visible);
		}
	}

	InteractionWidget->UpdateWidget(InteractebleData);
}

void AECLIPSE_HUD::OnMatchStateChanged(EECLIPSEMatchState State)
{
	if (CurrentWidget)
	{
		CurrentWidget->SetVisibility(ESlateVisibility::Hidden);
	}

	if (GameWidgets.Contains(State))
	{
		CurrentWidget = GameWidgets[State];
	}

	if (CurrentWidget)
	{
		CurrentWidget->SetVisibility(ESlateVisibility::Visible);
	}

	UE_LOG(LogTemp, Display, TEXT("Match State Changed: %s"), *UEnum::GetValueAsString(State));
}
