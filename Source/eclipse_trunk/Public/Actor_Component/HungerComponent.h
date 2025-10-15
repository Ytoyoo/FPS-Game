// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HungerComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ECLIPSE_TRUNK_API UHungerComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UHungerComponent();

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float max_hunger;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float current_hunger;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float decrease_rate;

	UFUNCTION(BlueprintCallable)
	void RestoreHunger(float amount);

private:
	FTimerHandle hunger_timer_handle;

	void DecreaseHunger();

protected:
	virtual void BeginPlay() override;

public:
	const bool IsHungry() const { return current_hunger < max_hunger * 0.2f; }	
};
