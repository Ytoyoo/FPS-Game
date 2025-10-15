// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Eclips_StaminaComponent.h"

// Sets default values for this component's properties
UEclips_StaminaComponent::UEclips_StaminaComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UEclips_StaminaComponent::BeginPlay()
{
	Super::BeginPlay();

	//Stamina = MAX_Stamina;
}

//void UEclips_StaminaComponent::ChangeStamina(float Value)
//{
//	const auto NextStamina = Stamina + Value;
//	Stamina = NextStamina;
//
//	if (Stamina <= 0) Stamina = 0.f;
//
//	const auto StaminPercent = GetStaminaPercent();
//
//	UE_LOG(LogTemp, Display, TEXT("Stamina: %f"), StaminPercent);
//}
