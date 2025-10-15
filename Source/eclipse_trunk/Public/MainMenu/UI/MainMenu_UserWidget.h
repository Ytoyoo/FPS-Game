// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MainMenu_UserWidget.generated.h"

class UButton;
class ULoadScreenWidget;

UCLASS()
class ECLIPSE_TRUNK_API UMainMenu_UserWidget : public UUserWidget
{
	GENERATED_BODY()

protected:

	UPROPERTY(meta = (BindWidget))
	UButton* StartGameButton;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "UI")
	TSubclassOf<ULoadScreenWidget> LoadScreenWidgetClass;

	virtual void NativeOnInitialized() override;
	
private:

	ULoadScreenWidget* LoadScreenWidget;

	UFUNCTION()
	void OnStartGame();
};
