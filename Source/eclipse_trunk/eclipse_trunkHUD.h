// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once 

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "eclipse_trunkHUD.generated.h"

UCLASS()
class Aeclipse_trunkHUD : public AHUD
{
	GENERATED_BODY()

public:
	Aeclipse_trunkHUD();

	/** Primary draw call for the HUD */
	virtual void DrawHUD() override;

private:
	/** Crosshair asset pointer */
	class UTexture2D* CrosshairTex;

};

