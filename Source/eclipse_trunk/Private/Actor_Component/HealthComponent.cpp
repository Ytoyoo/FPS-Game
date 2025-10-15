// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor_Component/HealthComponent.h"
#include "EclipseCharacter.h"

#include "UI/ECLIPSE_HUD.h"

// Sets default values for this component's properties
UHealthComponent::UHealthComponent()
{

}

void UHealthComponent::BeginPlay()
{
	hud = Cast<AECLIPSE_HUD>(GetWorld()->GetFirstPlayerController()->GetHUD());
}

void UHealthComponent::SetHealth(float health, UWorld* world)
{

	hud = Cast<AECLIPSE_HUD>(world->GetFirstPlayerController()->GetHUD());
	if (current_health <= 0) return;

	current_health -= health;
	hud->stats->health->SetPercent(current_health / 100.0f);
}
