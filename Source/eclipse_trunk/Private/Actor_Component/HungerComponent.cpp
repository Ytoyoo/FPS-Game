// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor_Component/HungerComponent.h"

// Sets default values for this component's properties
UHungerComponent::UHungerComponent()
{
	max_hunger = 100.0f;
	current_hunger = max_hunger;
	decrease_rate = 1.0f;
}

void UHungerComponent::BeginPlay() {
	Super::BeginPlay();

	GetWorld()->GetTimerManager().SetTimer(hunger_timer_handle, this, &UHungerComponent::DecreaseHunger, 10.0f, true);
}

void UHungerComponent::RestoreHunger(float amount)
{
	current_hunger = FMath::Clamp(current_hunger + amount, 0.0f, max_hunger);
}

void UHungerComponent::DecreaseHunger()
{
	current_hunger = FMath::Clamp(current_hunger - decrease_rate, 0.0f, max_hunger);
	if (current_hunger <= 0.0f) {
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("Your hunger is 0"));
	}
}
