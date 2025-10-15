// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Eclips_StaminaComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ECLIPSE_TRUNK_API UEclips_StaminaComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UEclips_StaminaComponent();

	//UFUNCTION(BlueprintCallable, Category = "UI")
	//float GetStaminaPercent() const { return Stamina / MAX_Stamina; }

	//UFUNCTION(BlueprintCallable, Category = "UI")
	//float GetStamina() const { return Stamina; }

	//void SetStamina(float Value) { Stamina = Value; }

	//void ChangeStamina(float Value);

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	float MAX_Stamina = 100.f;

	//UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	//float Stamina;

protected:
	virtual void BeginPlay() override;

	

private:

	
};
