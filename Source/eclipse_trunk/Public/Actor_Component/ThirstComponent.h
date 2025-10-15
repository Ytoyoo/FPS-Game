// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ThirstComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ECLIPSE_TRUNK_API UThirstComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UThirstComponent();

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float max_thirst;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float current_thirst;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float decrease_rate;

	UFUNCTION(BlueprintCallable)
	void Restorethirst(float amount);

private:
	FTimerHandle thirst_timer_handle;

	void Decreasethirst();

protected:
	virtual void BeginPlay() override;

public:	
	const bool IsThirsty() const { return current_thirst < max_thirst * 0.2f; }

		
};
