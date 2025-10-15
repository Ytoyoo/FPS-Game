// Fill out your copyright notice in the Description page of Project Settings.


#include "UX_UI/Auxiliary/W_Button.h"

void UW_Button::NativeConstruct()
{
	Super::NativeConstruct();

	//Устанавливаем текст на кнопке
	if (TXT_NameButton != nullptr)
	TXT_NameButton->SetText(FText::FText(NameButton));
}

