// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "Delegates/Delegate.h"
#include "Delegates/DelegateCombinations.h"
#include "Data/DialogueBase.h"
#include "Components/Quest/QuestManager.h"
#include "MyGameStateBase.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FButton, FResponses&, responses);

/**
 * 
 */

class FButton;

UCLASS()
class ECLIPSE_TRUNK_API AMyGameStateBase : public AGameStateBase
{
	GENERATED_BODY()

	AMyGameStateBase();

public:
	FButton answer_button;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Quest)
	UQuestManager* quest_manager;

	
};
