// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor_Component/TemperatureComponent.h"

// Sets default values for this component's properties
UTemperatureComponent::UTemperatureComponent()
{
	current_temperature = 37.0f;
	target_temperature = 37.0f;
	transition_speed = 50.0f;
}

void UTemperatureComponent::AdjustTemperature(float value, UWorld* world)
{
    target_temperature += value;

    World = world;

    if (!timer_handle.IsValid()) {
        World->GetTimerManager().SetTimer(timer_handle, this, &UTemperatureComponent::UpdateTemperature, 0.1f, true);
    }
}

void UTemperatureComponent::UpdateTemperature()
{
    if (FMath::Abs(current_temperature - target_temperature) > KINDA_SMALL_NUMBER) {
        current_temperature = FMath::FInterpTo(current_temperature, target_temperature, World->DeltaTimeSeconds, transition_speed);
        GEngine->AddOnScreenDebugMessage(-1, 1.5f, FColor::Green, FString::Printf(TEXT("Current temperature: %.2f"), current_temperature));
    }
    else {
        World->GetTimerManager().ClearTimer(timer_handle);
    }
}


