// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "TestMyInterface.generated.h"

// This class does not need to be modified.
// UInterface-> 날 알려줘라..
UINTERFACE(MinimalAPI)
class UTestMyInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class SPARTA_UNREAL_MASTER_API ITestMyInterface
{
	GENERATED_BODY()

	
public:

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Interface")
	void OnFireDetected(float Temperature, FVector HitLocation);

	// 도전과제
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Quest")
	void OnMonsterKilledNotification(int32 MonsterID);
};
