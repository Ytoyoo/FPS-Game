// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interfaces/InteractionInterface.h"
#include "EclipseBasePickup.generated.h"

class UItemBase;
class UDataTable;
struct FInteractableData;

UCLASS()
class ECLIPSE_TRUNK_API AEclipseBasePickup : public AActor, public IInteractionInterface
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AEclipseBasePickup();

	void InitializePikcup(const TSubclassOf<UItemBase> BaseClass, const int32 inQuantity);

	void InitializeDrop(UItemBase* ItemToDrop, const int32 inQuantity);

	FORCEINLINE UItemBase* GetItemData() { return ItemReference; }

	virtual void BeginFocus() override;
	virtual void EndFocus() override;

protected:
	
	virtual void BeginPlay() override;

	virtual void Interact(AEclipseCharacter* PlayerCharacter) override;
	void UpdateInteractableData();

	void TakePickup(AEclipseCharacter* Taker);

#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif

protected:

	UPROPERTY(VisibleAnywhere, Category = "Pickup | Components")
	UStaticMeshComponent* PickupMesh;

	UPROPERTY(EditInstanceOnly, Category = "Pickup | Item Database")
	UDataTable* ItemDataTable;

	UPROPERTY(EditInstanceOnly, Category = "Pickup | Item Database")
	FName DesiredItemID;

	UPROPERTY(VisibleAnywhere, Category = "Pickup | Item Reference")
	UItemBase* ItemReference;

	UPROPERTY(EditInstanceOnly, Category = "Pickup | Item Reference")
	int32 ItemQuantity;

	UPROPERTY(EditInstanceOnly, Category = "Pickup | Interaction")
	FInteractableData InstanceInteractableData;

};
