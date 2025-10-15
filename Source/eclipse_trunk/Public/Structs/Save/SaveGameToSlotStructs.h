// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Misc/DateTime.h"
#include "SaveGameToSlotStructs.generated.h"


USTRUCT(BlueprintType)
struct FCharacterData
{
	GENERATED_USTRUCT_BODY()
	//UPROPERTY()
	//TMap <> Characteristic
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CharacterData")
	FVector GatActorVectorLocation;
};



USTRUCT(BlueprintType)
struct ECLIPSE_TRUNK_API FSaveGameToSlotStructs
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SaveGameToSlot")
	FName NameLevel;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SaveGameToSlot")
	FDateTime DateTime;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SaveGameToSlot")
	FCharacterData CharacterData;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SaveGameToSlot")
	TSet <FString> ItemsOnLevel;

	FSaveGameToSlotStructs();
	~FSaveGameToSlotStructs();
};
