// Fill out your copyright notice in the Description page of Project Settings.


#include "UX_UI/Item/W_DisplayMassage.h"

void UW_DisplayMassage::NativeConstruct()
{
	Super::NativeConstruct();

}

void UW_DisplayMassage::SetTextMassage()
{
	//Устанавливаем текст
	if (TXT_Massage != nullptr)
		TXT_Massage->SetText(FText::FText(Massage));
}