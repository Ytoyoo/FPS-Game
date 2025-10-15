// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ColdZone.generated.h"

class UBoxComponent;
class AEclipseCharacter;

UCLASS()
class ECLIPSE_TRUNK_API AColdZone : public AActor
{
	GENERATED_BODY()

	AColdZone();
	
public:	
	TMap<AEclipseCharacter*, FTimerHandle> affected_characters;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UBoxComponent* zone;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float temperature_change;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float temperature_change_time = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int affected_time;

	int current_time;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UFUNCTION()
	void BeginOverlap(UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult);

	UFUNCTION()
	void EndOverlap(class UPrimitiveComponent* OverlappedComp, class AActor* OtherActor, class UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

public:	

	void ApplyTemperatureChange(AEclipseCharacter* character);

};
