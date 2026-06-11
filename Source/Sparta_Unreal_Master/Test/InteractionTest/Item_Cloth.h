// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Sparta_Unreal_Master/Test/InteractionTest/ItemBase.h"
#include "TestMyInterface.h"
#include "Item_Cloth.generated.h"

/**
 * 
 */
UCLASS()
class SPARTA_UNREAL_MASTER_API AItem_Cloth : public AItemBase, public ITestMyInterface
{
	GENERATED_BODY()

public:
	void OnFireDetected_Implementation(float Temperature, FVector HitLocation);

protected:
	UPROPERTY(EditAnywhere, Category = "Effects")
	TObjectPtr<class UParticleSystem> FireEffect;

	

};
