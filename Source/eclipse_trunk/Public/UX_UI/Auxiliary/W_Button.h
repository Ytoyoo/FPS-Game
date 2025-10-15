// Fill out your copyright notice in the Description page of Project Settings.

#pragma once


#include "CoreMinimal.h"
#include "Components/TextBlock.h"
#include "Blueprint/UserWidget.h"
#include "W_Button.generated.h"

class UTextBlock;

/**
 * 
 */
UCLASS()
class ECLIPSE_TRUNK_API UW_Button : public UUserWidget
{
	GENERATED_BODY()
	
public:

//=============================================================================================================
// WIDGET
//=============================================================================================================

	UPROPERTY(meta = (BindWidget)) UTextBlock* TXT_NameButton;

//=============================================================================================================
// VARIABLES
//=============================================================================================================

	UPROPERTY(EditAnywhere, Category = "Widget|Text")
	FText NameButton;

protected:

//=============================================================================================================
// FUNCTIONS
//=============================================================================================================

	virtual void NativeConstruct() override;
};
