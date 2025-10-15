// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor_Component/SleepComponent.h"

USleepComponent::USleepComponent()
{
	max_hours_without_sleep = 36.0f;
	hours_without_sleep = 0.0f;
	update_state = 60.0f;
	level = ESleepinessLevel::None;
}

void USleepComponent::BeginPlay()
{
	GetWorld()->GetTimerManager().SetTimer(sleep_timer_handle, this, &USleepComponent::IncreaseHourseWithoutSleep, update_state, true);
}

void USleepComponent::IncreaseHourseWithoutSleep()
{
	hours_without_sleep += 1.0f;
	UpdateSleepinessLevel();

	if (level == ESleepinessLevel::Critical) {
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("your slepiness level is critical!"));
	}
}

void USleepComponent::UpdateSleepinessLevel()
{
	ESleepinessLevel new_level = ESleepinessLevel::None;

	if (hours_without_sleep >= max_hours_without_sleep) {
		new_level = ESleepinessLevel::Critical;
	}
	else if (hours_without_sleep >= 24.0f) {
		new_level = ESleepinessLevel::Severe;
	}
	else if (hours_without_sleep >= 18.0f) {
		new_level = ESleepinessLevel::Moderate;
	}
	else if (hours_without_sleep >= 12.0f) {
		new_level = ESleepinessLevel::Mild;
	}

	if (new_level != level) {
		level = new_level;
	}

	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Emerald, FString::Printf(TEXT("update sleep level to: %d"), (int)level));
}

void USleepComponent::RestoreSleep(float hours)
{
	hours_without_sleep = FMath::Clamp(hours_without_sleep - hours, 0.0f, max_hours_without_sleep);
	UpdateSleepinessLevel();
}
