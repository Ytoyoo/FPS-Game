// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/ProgressBar.h"
#include "CharacterStats.generated.h"

/**
 * 
 */
UCLASS()
class ECLIPSE_TRUNK_API UCharacterStats : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(meta=(BindWidget))
	UProgressBar* endurance;

	UPROPERTY(meta = (BindWidget))
	UProgressBar* health;
	
};
