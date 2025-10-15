// Fill out your copyright notice in the Description page of Project Settings.


#include "Other/Triggers/InfectionZone.h"
#include "Components/BoxComponent.h"
#include "Kismet/GameplayStatics.h"

#include "EclipseCharacter.h"

// Sets default values
AInfectionZone::AInfectionZone()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	zone = CreateDefaultSubobject<UBoxComponent>(TEXT("InfectionZone"));
	RootComponent = zone;

}

// Called when the game starts or when spawned
void AInfectionZone::BeginPlay()
{
	Super::BeginPlay();

	zone->OnComponentBeginOverlap.AddDynamic(this, &AInfectionZone::BeginOverlap);
	zone->OnComponentEndOverlap.AddDynamic(this, &AInfectionZone::EndOverlap);
	
}

void AInfectionZone::BeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	float last = 0;

	AEclipseCharacter* character = Cast<AEclipseCharacter>(OtherActor);
	if (character && !infected_characters.Contains(character)) {
		FTimerHandle timer_handle;
		FTimerDelegate timer_delegate;

		timer_delegate.BindUObject(this, &AInfectionZone::ApplyDamage, character);
		GetWorldTimerManager().SetTimer(timer_handle, timer_delegate, damage_time, true);
		
		infected_characters.Add(character, timer_handle);
	}
}

void AInfectionZone::EndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	AEclipseCharacter* character = Cast<AEclipseCharacter>(OtherActor);
	if (character && infected_characters.Contains(character)) {
		FTimerHandle timer_handle = infected_characters[character];
		GetWorldTimerManager().ClearTimer(timer_handle);
		
		infected_characters.Remove(character);

		current_time = 0;
	}
}

void AInfectionZone::ApplyDamage(AEclipseCharacter* character)
{
	if (character) {
		if (current_time >= infected_time) {
			character->StartInfection(character);
		}

		UGameplayStatics::ApplyDamage(character, damage, nullptr, nullptr, nullptr);
		current_time++;

		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Emerald, FString::Printf(TEXT("time to infect: %d"), infected_time - current_time));
	}
}
