// Copyright Epic Games, Inc. All Rights Reserved.

#include "S_A_DGameMode.h"
#include "S_A_DCharacter.h"
#include "UObject/ConstructorHelpers.h"

AS_A_DGameMode::AS_A_DGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}
