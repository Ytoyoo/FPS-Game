// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/MyGameStateBase.h"

AMyGameStateBase::AMyGameStateBase() {
	quest_manager = CreateDefaultSubobject<UQuestManager>(TEXT("QuestManager"));
}