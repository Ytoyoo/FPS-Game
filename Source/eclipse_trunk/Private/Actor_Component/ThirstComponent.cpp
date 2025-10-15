// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor_Component/ThirstComponent.h"

UThirstComponent::UThirstComponent()
{
	max_thirst = 100.0f;
	current_thirst = max_thirst;
	decrease_rate = 1.0f;
}

void UThirstComponent::BeginPlay() {
	Super::BeginPlay();

	GetWorld()->GetTimerManager().SetTimer(thirst_timer_handle, this, &UThirstComponent::Decreasethirst, 10.0f, true);
}

void UThirstComponent::Restorethirst(float amount)
{
	current_thirst = FMath::Clamp(current_thirst + amount, 0.0f, max_thirst);
}

void UThirstComponent::Decreasethirst()
{
	current_thirst = FMath::Clamp(current_thirst - decrease_rate, 0.0f, max_thirst);
	if (current_thirst <= 0.0f) {
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("Your thirst is 0"));
	}
}

