// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HealthComponent.generated.h"

class AECLIPSE_HUD;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ECLIPSE_TRUNK_API UHealthComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UHealthComponent();

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float max_health;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float current_health;

	UFUNCTION(BlueprintCallable)
	void SetHealth(float health, UWorld* world);

protected:
	virtual void BeginPlay() override;

private:
	AECLIPSE_HUD* hud;	
};
