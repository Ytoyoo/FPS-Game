// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "TemperatureComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ECLIPSE_TRUNK_API UTemperatureComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UTemperatureComponent();

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float current_temperature;
	
	UFUNCTION(BlueprintCallable)
	void AdjustTemperature(float value, UWorld* world);

protected:
	float target_temperature;
	float transition_speed;

private:
	FTimerHandle timer_handle;

	UWorld* World;

	void UpdateTemperature();	
};
