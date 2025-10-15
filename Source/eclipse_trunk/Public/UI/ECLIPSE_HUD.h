// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "Structs/Inems/CoreTypes.h"
#include "UI/Widget/CharacterStats.h"
#include "ECLIPSE_HUD.generated.h"

struct FInteractableData;
class UMainMenu;
class UInteractionWidget;

UCLASS()
class ECLIPSE_TRUNK_API AECLIPSE_HUD : public AHUD
{
	GENERATED_BODY()
	
public:

	UPROPERTY(EditDefaultsOnly, Category = "Widget")
	TSubclassOf<UUserWidget> PlayerHUDWidgetClass;

	UPROPERTY(EditDefaultsOnly, Category = "Widget")
	TSubclassOf<UMainMenu> MainMenuClass;

	UPROPERTY(EditDefaultsOnly, Category = "Widget")
	TSubclassOf<UInteractionWidget> InteractionWidgetClass;

	UPROPERTY(EditDefaultsOnly, Category = "Widget")
	TSubclassOf<UUserWidget> PauseWidgetClass;

	bool bIsMenuVisible;

	//new
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	UCharacterStats* stats;

public:

	AECLIPSE_HUD();

	void DisplayMenu();
	void HideMenu();
	void ToggleMenu();

	void ShowInteractionWidget();
	void HideInteractionWidget();
	void UpdateInteractionWidget(const FInteractableData* InteractebleData) const;

protected:

	UPROPERTY()
	UUserWidget* PlayerHUDWidget;

	UPROPERTY()
	UMainMenu* MainMenuWidget;

	UPROPERTY()
	UInteractionWidget* InteractionWidget;

	UPROPERTY()
	UUserWidget* PauseWidget;

protected:

	virtual void BeginPlay() override;

private:

	UPROPERTY()
	TMap<EECLIPSEMatchState, UUserWidget*> GameWidgets;

	UPROPERTY()
	UUserWidget* CurrentWidget = nullptr;

private:

	void OnMatchStateChanged(EECLIPSEMatchState State);

};
