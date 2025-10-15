// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InfectionZone.generated.h"

class UBoxComponent;
class AEclipseCharacter;

UCLASS()
class ECLIPSE_TRUNK_API AInfectionZone : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AInfectionZone();

	TMap<AEclipseCharacter*, FTimerHandle> infected_characters;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UBoxComponent* zone;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float damage;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float damage_time = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int infected_time;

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
	void ApplyDamage(AEclipseCharacter* character);

};
