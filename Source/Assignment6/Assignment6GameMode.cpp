// Copyright Epic Games, Inc. All Rights Reserved.

#include "Assignment6GameMode.h"
#include "Assignment6Character.h"
#include "UObject/ConstructorHelpers.h"

AAssignment6GameMode::AAssignment6GameMode()
	: Super()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnClassFinder(TEXT("/Game/FirstPerson/Blueprints/BP_FirstPersonCharacter"));
	DefaultPawnClass = PlayerPawnClassFinder.Class;

}
