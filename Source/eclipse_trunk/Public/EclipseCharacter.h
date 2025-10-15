// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "LPSPSCharacter.h"
#include "Interfaces/InteractionInterface.h"
#include "EclipseCharacter.generated.h"

class UInputComponent;
class UECLIPSE_InventoryComponent;
class AECLIPSE_HUD;

class UHealthComponent;
class UEnduranceComponent;
class UThirstComponent;
class UHungerComponent;
class USleepComponent;
class UTemperatureComponent;
class UCraftingComponent;

class UItemBase;

USTRUCT()
struct FInterationData
{
	GENERATED_USTRUCT_BODY();

	FInterationData() : CurrentInteractable(nullptr), LastInteractionCheckTime(0.0f)
	{

	};

	UPROPERTY()
	AActor* CurrentInteractable;

	UPROPERTY()
	float LastInteractionCheckTime;
};

UCLASS()
class ECLIPSE_TRUNK_API AEclipseCharacter : public ALPSPSCharacter
{
	GENERATED_BODY()

public:

	AEclipseCharacter();

	FORCEINLINE bool IsInteracting() const { return GetWorldTimerManager().IsTimerActive(TimerHandle_Interation); }

	UECLIPSE_InventoryComponent* GetInventory() const 
	{
		return PlayerInventory; 
	}

	void UpdateInteractionWidget() const;

	void DropItem(UItemBase* ItemToDrop, const int32 QuantityToDrop);

	void SetHealthPoint(float NewHealth) { HealthPoint = NewHealth; }
	float GetHealthPoint() { return HealthPoint; }

	void SetStamina(float NewStamina) { Stamina = NewStamina; }
	float GetStamina() { return Stamina; }

	UFUNCTION(BlueprintCallable)
	void StartInfection(AEclipseCharacter* character);

	UFUNCTION(BlueprintCallable)
	void AdjustBodyTemperature(float value);

public:

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	AECLIPSE_HUD* HUD;

	//1.1
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Camera)
	FVector quest_location;
	/** Base turn rate, in deg/sec. Other scaling may affect final turn rate. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category=Camera)
	float BaseTurnRate;

	//1.2
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Category = Stats, meta = (AllowPrivateAccess = "true"))
	UHealthComponent* health;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Category = Stats, meta = (AllowPrivateAccess = "true"))
	UEnduranceComponent* endurance;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Category = Stats, meta = (AllowPrivateAccess = "true"))
	UHungerComponent* hunger;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Category = Stats, meta = (AllowPrivateAccess = "true"))
	UThirstComponent* thirst;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Category = Stats, meta = (AllowPrivateAccess = "true"))
	USleepComponent* sleepiness;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Category = Stats, meta = (AllowPrivateAccess = "true"))
	UTemperatureComponent* temperature;

	UPROPERTY(VisibleAnywhere, Instanced, Transient, BlueprintReadWrite, Category = "Crafting")
	UCraftingComponent* crafting_component;


protected:

	struct TouchData
	{
		TouchData() { bIsPressed = false;Location=FVector::ZeroVector;}
		bool bIsPressed;
		ETouchIndex::Type FingerIndex;
		FVector Location;
		bool bMoved;
	};
	TouchData	TouchItem;

	UPROPERTY(VisibleAnywhere, Category = "Character | Intaraction")
	TScriptInterface<IInteractionInterface> TargetInteractable;

	UPROPERTY(VisibleAnywhere, Transient, Category = "Character | Intaraction")
	UECLIPSE_InventoryComponent* PlayerInventory;

	float IntarectionChekFrequency;
	float IntarectionChekDistance;

	FTimerHandle TimerHandle_Interation;
	FInterationData InteractionData;

	float HealthPoint;
	float Stamina;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float damage;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float infected_time = 10.0f;

protected:

	virtual void BeginPlay() override;

	virtual void SetupPlayerInputComponent(UInputComponent* InputComponent) override;

	virtual void Tick(float delta_seconds) override;

	void PerformInteractionCheck();
	void FoundInteractable(AActor* NewInteractable);
	void NoInteractableFound();
	void BeginInteract();
	void EndInteract();
	void Interact();

	void ToggleMenu();

	//1.1
	void TryEnableTouchscreenMovement(UInputComponent* InputComponent);
	void BeginTouch(const ETouchIndex::Type FingerIndex, const FVector Location);
	void EndTouch(const ETouchIndex::Type FingerIndex, const FVector Location);
	void TouchUpdate(const ETouchIndex::Type FingerIndex, const FVector Location);

	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;

private:

	//1.1
	void Interact_2();

	void ApplyDamage();
	void StopDamage();

public:

	FTimerHandle timer_handle;
	FTimerHandle end_timer_handle;

	//1.1
	/** Returns FirstPersonCameraComponent subobject **/
	//FORCEINLINE class UCameraComponent* GetFirstPersonCameraComponent() const { return FirstPersonCameraComponent; }

	FORCEINLINE class UHealthComponent* GetHealthComponent() const { return health; }
	FORCEINLINE class UEnduranceComponent* GetEnduranceComponent() const { return endurance; }
	
};
