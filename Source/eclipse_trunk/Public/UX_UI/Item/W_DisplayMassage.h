// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/TextBlock.h"
#include "Blueprint/UserWidget.h"
#include "W_DisplayMassage.generated.h"

/**
 * 
 */
UCLASS()
class ECLIPSE_TRUNK_API UW_DisplayMassage : public UUserWidget
{
	GENERATED_BODY()
	
public:
//=============================================================================================================
// WIDGET
//=============================================================================================================

	UPROPERTY(meta = (BindWidget)) UTextBlock* TXT_Massage;

//=============================================================================================================
// VARIABLES
//=============================================================================================================

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Widget|Text")
	FText Massage;

	UFUNCTION(BlueprintCallable)
	void SetTextMassage();

protected:

//=============================================================================================================
// FUNCTIONS
//=============================================================================================================

	virtual void NativeConstruct() override;

};
