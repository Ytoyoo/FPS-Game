// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "LoadScreenWidget.generated.h"

class UButton;

UCLASS()
class ECLIPSE_TRUNK_API ULoadScreenWidget : public UUserWidget
{
	GENERATED_BODY()

public:

	UFUNCTION()
	void ShowContinueButton();
	
protected:

	UPROPERTY(meta = (BindWidget))
	UButton* ContinueButton;

	virtual void NativeOnInitialized() override;

private:

	double CurrentTime;
	double NeedTime;

	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	UFUNCTION()
	void OnContinueClicked();

};
