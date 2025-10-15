// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor_Component/EnduranceComponent.h"

#include "UI/ECLIPSE_HUD.h"

// Sets default values for this component's properties
UEnduranceComponent::UEnduranceComponent()
{
    PrimaryComponentTick.bCanEverTick = true;

    // Задаём значения по умолчанию
    max_endurance = 100.0f;
    current_endurance = max_endurance;
}

void UEnduranceComponent::BeginPlay()
{
    Super::BeginPlay();

    if (!hud)
    {
        hud = Cast<AECLIPSE_HUD>(GetWorld()->GetFirstPlayerController()->GetHUD());
    }
}

void UEnduranceComponent::TickComponent(float delta_time, ELevelTick type, FActorComponentTickFunction* function)
{
    Super::TickComponent(delta_time, type, function);

    time_last_use += delta_time;

    if (time_last_use >= 2.0f)
    {
        ResetEndurance(delta_time);
    }
}

void UEnduranceComponent::SetEndurance(float endurance)
{
    if (current_endurance >= endurance)
    {
        current_endurance -= endurance;

        if (hud && hud->stats && hud->stats->endurance)
        {
            hud->stats->endurance->SetPercent(current_endurance / max_endurance);
        }

        time_last_use = 0.0f;
    }
}

void UEnduranceComponent::ResetEndurance(float delta_time)
{
    if (current_endurance < max_endurance)
    {
        current_endurance = FMath::Clamp(current_endurance + 5.0f * delta_time, 0.0f, max_endurance);

        if (hud && hud->stats && hud->stats->endurance)
        {
            hud->stats->endurance->SetPercent(current_endurance / max_endurance);
        }
    }
}
