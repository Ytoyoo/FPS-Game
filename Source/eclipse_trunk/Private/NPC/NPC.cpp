// Fill out your copyright notice in the Description page of Project Settings.


#include "NPC/NPC.h"

#include "Components/WidgetComponent.h"
#include "Components/CapsuleComponent.h"
#include "Actor_Component/DialogueComponent.h"
#include "Blueprint/UserWidget.h"
#include "UI/ECLIPSE_HUD.h"
#include "EclipseCharacter.h"
#include "UI/Interaction/Dialogue/DialogueWidget.h"

// Sets default values
ANPC::ANPC()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	RootComponent = GetCapsuleComponent();

	dialogue = CreateDefaultSubobject<UDialogueComponent>(TEXT("DialogueComponent"));
}

// Called when the game starts or when spawned
void ANPC::BeginPlay()
{
	Super::BeginPlay();
}

void ANPC::Interact_Implementation(AActor* instigator) {

	if (!dialogue)
	{
		UE_LOG(LogTemp, Error, TEXT("Dialogue is nullptr!"));
		return;
	}

	dialogue->StartDialogue(FName("first"));
}

