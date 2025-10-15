// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ECLIPSE_PauseWidget.generated.h"

class UButton;
class ULoadScreenWidget;
class UECLIPSE_SaveGame;

UCLASS()
class ECLIPSE_TRUNK_API UECLIPSE_PauseWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:

	virtual bool Initialize() override;

protected:

	UPROPERTY(meta = (BindWidget))
	UButton* ClearPauseButton;
	
	UPROPERTY(meta = (BindWidget))
	UButton* GoToMainMenuButton;

	UPROPERTY(meta = (BindWidget))
	UButton* LoadSaveButton;

	UPROPERTY(meta = (BindWidget))
	UButton* SaveGameButton;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "UI")
	TSubclassOf<ULoadScreenWidget> LoadScreenWidgetClass;

private:

	ULoadScreenWidget* LoadScreenWidget;

	UECLIPSE_SaveGame* SaveGameObj;

private:

	UFUNCTION()
	void OnClearPause();

	UFUNCTION()
	void OnGoToMainMenu();

	UFUNCTION()
	void OnLoadSave();

	UFUNCTION()
	void OnSaveGame();
};
