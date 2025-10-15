// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "UX_UI/Menu/W_MainMenu.h"
#include "Blueprint/UserWidget.h"

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "GI_GameInstance.generated.h"

/**
 * 
 */
UCLASS()
class ECLIPSE_TRUNK_API UGI_GameInstance : public UGameInstance
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SaveGameToSlot")
	int32 Inte = 0;
};
