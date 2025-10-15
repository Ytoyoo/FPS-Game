#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "CoreTypes.generated.h"

UENUM(BlueprintType)
enum class EECLIPSEMatchState : uint8
{
	WaitingToStart = 0,
	InProgress,
	Pause,
	GameOver
};

DECLARE_MULTICAST_DELEGATE_OneParam(FOnMatchStateChanged, EECLIPSEMatchState);

