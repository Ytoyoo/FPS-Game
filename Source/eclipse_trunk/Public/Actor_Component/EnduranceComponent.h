// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "EnduranceComponent.generated.h"

class AECLIPSE_HUD;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ECLIPSE_TRUNK_API UEnduranceComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UEnduranceComponent();

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float max_endurance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float current_endurance;

	UFUNCTION(BlueprintCallable)
	void SetEndurance(float endurance);

	UFUNCTION(BlueprintCallable)
	void ResetEndurance(float delta_time);

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float delta_time, ELevelTick type, FActorComponentTickFunction* function) override;

private:
	AECLIPSE_HUD* hud;

	float time_last_use;	
};
