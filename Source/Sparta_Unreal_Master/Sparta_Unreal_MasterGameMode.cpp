// Copyright Epic Games, Inc. All Rights Reserved.

#include "Sparta_Unreal_MasterGameMode.h"
#include "Sparta_Unreal_MasterCharacter.h"
#include "UObject/ConstructorHelpers.h"

ASparta_Unreal_MasterGameMode::ASparta_Unreal_MasterGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}
