// Fill out your copyright notice in the Description page of Project Settings.


#include "EclipseCharacter.h"

#include "DrawDebugHelpers.h"
#include "Items/ItemBase.h"
#include "UI/ECLIPSE_HUD.h"
#include "Components/ECLIPSE_InventoryComponent.h"
#include "Pickups/EclipseBasePickup.h"
#include "GameFramework/PlayerController.h"
#include "Interfaces/Interactable.h"
#include "Kismet/GameplayStatics.h"

#include "Actor_Component/EnduranceComponent.h"
#include "Actor_Component/HealthComponent.h"
#include "Actor_Component/HungerComponent.h"
#include "Actor_Component/ThirstComponent.h"
#include "Actor_Component/SleepComponent.h"
#include "Actor_Component/TemperatureComponent.h"
#include "Components/Craft/CraftingComponent.h"


AEclipseCharacter::AEclipseCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	BaseTurnRate = 45.f;

	PlayerInventory = CreateDefaultSubobject<UECLIPSE_InventoryComponent>(TEXT("PlayerInventory"));
	PlayerInventory->SetSlotsCapacity(20);
	PlayerInventory->SetWeightCapacity(50.f);

	IntarectionChekFrequency = 0.1;
	IntarectionChekDistance = 225.f;

	health = CreateDefaultSubobject<UHealthComponent>(TEXT("HealthComponent"));
	health->max_health = 100.0f;
	health->current_health = 100.0f;

	endurance = CreateDefaultSubobject<UEnduranceComponent>(TEXT("EnduranceComponent"));
	endurance->max_endurance = 100.0f;
	endurance->current_endurance = 100.0f;

	hunger = CreateDefaultSubobject<UHungerComponent>(TEXT("HungerComponent"));

	thirst = CreateDefaultSubobject<UThirstComponent>(TEXT("ThirstComponent"));

	sleepiness = CreateDefaultSubobject<USleepComponent>(TEXT("SleepComponent"));

	temperature = CreateDefaultSubobject<UTemperatureComponent>(TEXT("TemperatureComponent"));

	crafting_component = CreateDefaultSubobject<UCraftingComponent>(TEXT("CraftingComponent"));
}

void AEclipseCharacter::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(LogTemp, Warning, TEXT("Character BeginPlay: GetWorld() is %s"),
        GetWorld() ? TEXT("Valid") : TEXT("Null"));

	HUD = Cast<AECLIPSE_HUD>(GetWorld()->GetFirstPlayerController()->GetHUD());

}

void AEclipseCharacter::Tick(float delta_seconds)
{
	Super::Tick(delta_seconds);

	if(GetWorld()->TimeSince(InteractionData.LastInteractionCheckTime) > IntarectionChekFrequency)
	{
		PerformInteractionCheck();
	}

}

void AEclipseCharacter::SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent)
{

	// set up gameplay key bindings
	check(PlayerInputComponent);

	PlayerInputComponent->BindAction("Interact", IE_Pressed, this, &AEclipseCharacter::BeginInteract);
	PlayerInputComponent->BindAction("Interact", IE_Released, this, &AEclipseCharacter::EndInteract);

	PlayerInputComponent->BindAction("ToggleMenu", IE_Pressed, this, &AEclipseCharacter::ToggleMenu);

	//1.1
	PlayerInputComponent->BindAction("Interact_2", IE_Pressed, this, &AEclipseCharacter::Interact_2);

	// Attempt to enable touch screen movement
	TryEnableTouchscreenMovement(PlayerInputComponent);

}

void AEclipseCharacter::PerformInteractionCheck()
{
	InteractionData.LastInteractionCheckTime = GetWorld()->GetTimeSeconds();

	FVector TraceStart{ GetPawnViewLocation() };
	FVector TraceEnd{ TraceStart + (GetViewRotation().Vector() * IntarectionChekDistance) };

	//DrawDebugLine(GetWorld(), TraceStart, TraceEnd, FColor::Red, false, 1.f, 0, 2.f);

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);
	FHitResult TraceHit;

	if (GetWorld()->LineTraceSingleByChannel(TraceHit, TraceStart, TraceEnd, ECC_Visibility, QueryParams))
	{
		if (TraceHit.GetActor()->GetClass()->ImplementsInterface(UInteractionInterface::StaticClass()))
		{

			if (TraceHit.GetActor() != InteractionData.CurrentInteractable)
			{
				FoundInteractable(TraceHit.GetActor());
				return;
			}

			if (TraceHit.GetActor() == InteractionData.CurrentInteractable)
			{
				return;
			}
		}
	}

	NoInteractableFound();

}

void AEclipseCharacter::FoundInteractable(AActor* NewInteractable)
{
	if (IsInteracting())
	{
		EndInteract();
	}

	if (InteractionData.CurrentInteractable)
	{
		TargetInteractable = InteractionData.CurrentInteractable;
		TargetInteractable->EndFocus();
	}

	InteractionData.CurrentInteractable = NewInteractable;
	TargetInteractable = NewInteractable;

	HUD->UpdateInteractionWidget(&TargetInteractable->InteractebleData);

	TargetInteractable->BeginFocus();
}

void AEclipseCharacter::NoInteractableFound()
{

	if (IsInteracting())
	{
		GetWorldTimerManager().ClearTimer(TimerHandle_Interation);
	}

	if (InteractionData.CurrentInteractable)
	{
		if (IsValid(TargetInteractable.GetObject()))
		{
			TargetInteractable->EndFocus();
		}

		HUD->HideInteractionWidget();

		InteractionData.CurrentInteractable = nullptr;
		TargetInteractable = nullptr;
	}
}

void AEclipseCharacter::BeginInteract()
{
	//chek
	PerformInteractionCheck();

	if (InteractionData.CurrentInteractable)
	{
		if (IsValid(TargetInteractable.GetObject()))
		{
			TargetInteractable->BeginInteract();

			if (FMath::IsNearlyZero(TargetInteractable->InteractebleData.IntaractionDuration, 0.1f))
			{
				Interact();
			}
			else
			{
				GetWorldTimerManager().SetTimer(TimerHandle_Interation,
					this,
					&AEclipseCharacter::Interact,
					TargetInteractable->InteractebleData.IntaractionDuration,
					false);
			}
		}
	}
}

void AEclipseCharacter::EndInteract()
{
	GetWorldTimerManager().ClearTimer(TimerHandle_Interation);

	if (IsValid(TargetInteractable.GetObject()))
	{
		TargetInteractable->EndInteract();
	}
}

void AEclipseCharacter::Interact()
{
	GetWorldTimerManager().ClearTimer(TimerHandle_Interation);

	if (IsValid(TargetInteractable.GetObject()))
	{
		TargetInteractable->Interact(this);
	}
}

void AEclipseCharacter::UpdateInteractionWidget() const
{
	if (IsValid(TargetInteractable.GetObject()))
	{
		HUD->UpdateInteractionWidget(&TargetInteractable->InteractebleData);
	}
}

void AEclipseCharacter::DropItem(UItemBase* ItemToDrop, const int32 QuantityToDrop)
{
	if (PlayerInventory->FindMatchingItem(ItemToDrop))
	{
		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = this;
		SpawnParams.bNoFail = true;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

		const FVector SpawnLocation{ GetActorLocation() + (GetActorForwardVector() * 50.f) };
		const FTransform SpawnTrancform(GetActorRotation(), SpawnLocation);

		const int32 RemoveQuantiry = PlayerInventory->RemoveAmountOfItem(ItemToDrop, QuantityToDrop);

		AEclipseBasePickup* Pickup = GetWorld()->SpawnActor<AEclipseBasePickup>(AEclipseBasePickup::StaticClass(), SpawnTrancform, SpawnParams);

		Pickup->InitializeDrop(ItemToDrop, RemoveQuantiry);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Item to drop is null!!!"));
	}
}

void AEclipseCharacter::ToggleMenu()
{
	HUD->ToggleMenu();
}

//1.1
void AEclipseCharacter::BeginTouch(const ETouchIndex::Type FingerIndex, const FVector Location)
{
	// If touch is already pressed check the index. If it is not the same as the current touch assume a second touch and thus we want to fire
	if (TouchItem.bIsPressed == true)
	{
		//
	}
	else 
	{
		//
		// Cache the finger index and touch location and flag we are processing a touch
		TouchItem.bIsPressed = true;
		TouchItem.FingerIndex = FingerIndex;
		TouchItem.Location = Location;
		TouchItem.bMoved = false;
		//
	}
}

void AEclipseCharacter::EndTouch(const ETouchIndex::Type FingerIndex, const FVector Location)
{
	//
	// If we didn't record the start event do nothing, or this is a different index
	if((TouchItem.bIsPressed == false) || ( TouchItem.FingerIndex != FingerIndex) )
	{
		return;
	}
	//


	// Flag we are no longer processing the touch event
	TouchItem.bIsPressed = false;
}

void AEclipseCharacter::TouchUpdate(const ETouchIndex::Type FingerIndex, const FVector Location)
{
	// If we are processing a touch event and this index matches the initial touch event process movement
	if ((TouchItem.bIsPressed == true) && (TouchItem.FingerIndex == FingerIndex))
	{
		if (GetWorld() != nullptr)
		{
			UGameViewportClient* ViewportClient = GetWorld()->GetGameViewport();
			if (ViewportClient != nullptr)
			{
				FVector MoveDelta = Location - TouchItem.Location;
				FVector2D ScreenSize;
				ViewportClient->GetViewportSize(ScreenSize);
				FVector2D ScaledDelta = FVector2D(MoveDelta.X, MoveDelta.Y) / ScreenSize;
				if (FMath::Abs(ScaledDelta.X) >= (4.0f / ScreenSize.X))
				{
					TouchItem.bMoved = true;
					float Value = ScaledDelta.X * BaseTurnRate;
					AddControllerYawInput(Value);
				}
				if (FMath::Abs(ScaledDelta.Y) >= (4.0f / ScreenSize.Y))
				{
					TouchItem.bMoved = true;
					float Value = ScaledDelta.Y* BaseTurnRate;
					AddControllerPitchInput(Value);
				}
				TouchItem.Location = Location;
			}
			TouchItem.Location = Location;
		}
	}
}

void AEclipseCharacter::StartInfection(AEclipseCharacter* character)
{
	GetWorldTimerManager().SetTimer(timer_handle, this, &AEclipseCharacter::ApplyDamage, 1.0f, true);
	GetWorldTimerManager().SetTimer(end_timer_handle, this, &AEclipseCharacter::StopDamage, infected_time, false);

	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("infected!"));
}

void AEclipseCharacter::AdjustBodyTemperature(float value)
{
	UE_LOG(LogTemp, Warning, TEXT("Character BeginPlay: GetWorld() is %s"),
        GetWorld() ? TEXT("Valid") : TEXT("Null"));

	temperature->AdjustTemperature(value, GetWorld());
}

float AEclipseCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	health->SetHealth(DamageAmount, GetWorld());

	return Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
}

void AEclipseCharacter::TryEnableTouchscreenMovement(UInputComponent* PlayerInputComponent)
{
	PlayerInputComponent->BindTouch(EInputEvent::IE_Pressed, this, &AEclipseCharacter::BeginTouch);
	PlayerInputComponent->BindTouch(EInputEvent::IE_Released, this, &AEclipseCharacter::EndTouch);
	PlayerInputComponent->BindTouch(EInputEvent::IE_Repeat, this, &AEclipseCharacter::TouchUpdate);	
}

void AEclipseCharacter::Interact_2()
{

	FVector pos;
	FRotator rot;

	Controller->GetPlayerViewPoint(pos, rot);
	
	FVector end = (rot.Vector() * 300.0f) + pos;

	FHitResult hit;
	FCollisionQueryParams cqp;
	
	cqp.AddIgnoredActor(this);

	if (GetWorld()->LineTraceSingleByChannel(hit, pos, end, ECC_Visibility, cqp)) {
		if (hit.GetActor()->GetClass()->ImplementsInterface(UInteractable::StaticClass())) {
			IInteractable::Execute_Interact(hit.GetActor(), this);
		}
	}
}

void AEclipseCharacter::ApplyDamage()
{
	UGameplayStatics::ApplyDamage(this, damage, nullptr, nullptr, nullptr);
}

void AEclipseCharacter::StopDamage()
{
	GetWorld()->GetTimerManager().ClearTimer(timer_handle);
}
