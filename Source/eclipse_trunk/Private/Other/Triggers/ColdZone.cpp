// Fill out your copyright notice in the Description page of Project Settings.


#include "Other/Triggers/ColdZone.h"
#include "Components/BoxComponent.h"

#include "EclipseCharacter.h"

// Sets default values
AColdZone::AColdZone()
{
 	zone = CreateDefaultSubobject<UBoxComponent>(TEXT("ColdZone"));
	RootComponent = zone;

}

// Called when the game starts or when spawned
void AColdZone::BeginPlay()
{
	Super::BeginPlay();

	zone->OnComponentBeginOverlap.AddDynamic(this, &AColdZone::BeginOverlap);
	zone->OnComponentEndOverlap.AddDynamic(this, &AColdZone::EndOverlap);
	
}

void AColdZone::BeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    AEclipseCharacter* character = Cast<AEclipseCharacter>(OtherActor);
    if (character && !affected_characters.Contains(character)) {
        FTimerHandle timer_handle;
        FTimerDelegate timer_delegate;

        timer_delegate.BindUObject(this, &AColdZone::ApplyTemperatureChange, character);
        GetWorldTimerManager().SetTimer(timer_handle, timer_delegate, temperature_change_time, true);

        affected_characters.Add(character, timer_handle);
    }
}

void AColdZone::EndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
    AEclipseCharacter* character = Cast<AEclipseCharacter>(OtherActor);
    if (character && affected_characters.Contains(character)) {
        FTimerHandle timer_handle = affected_characters[character];
        GetWorldTimerManager().ClearTimer(timer_handle);

        affected_characters.Remove(character);
    }
}

void AColdZone::ApplyTemperatureChange(AEclipseCharacter* character)
{
    if (character) {
        character->AdjustBodyTemperature(temperature_change);
        GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Emerald, FString::Printf(TEXT("Applied new temperature!")));
    }
}

