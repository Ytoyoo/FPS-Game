// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SleepComponent.generated.h"

UENUM(BlueprintType)
enum class ESleepinessLevel : uint8 {
	None UMETA(DisplayName="None"),
	Mild UMETA(DisplayName = "Mild"),
	Moderate UMETA(DisplayName = "Moderate"),
	Severe UMETA(DisplayName = "Severe"),
	Critical UMETA(DisplayName = "Critical")
};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ECLIPSE_TRUNK_API USleepComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	USleepComponent();

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float max_hours_without_sleep;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float update_state;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	ESleepinessLevel level;

	UFUNCTION(BlueprintCallable)
	void RestoreSleep(float hours);

protected:
	virtual void BeginPlay() override;

private:
	float hours_without_sleep;

	FTimerHandle sleep_timer_handle;

	void UpdateSleepinessLevel();

	void IncreaseHourseWithoutSleep();

public:
	const bool NeedSleep() const { return level >= ESleepinessLevel::Mild; }	
};
