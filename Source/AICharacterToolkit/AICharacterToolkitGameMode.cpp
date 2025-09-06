// Copyright Epic Games, Inc. All Rights Reserved.

#include "AICharacterToolkitGameMode.h"
#include "AICharacterToolkitCharacter.h"
#include "UObject/ConstructorHelpers.h"

AAICharacterToolkitGameMode::AAICharacterToolkitGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}
