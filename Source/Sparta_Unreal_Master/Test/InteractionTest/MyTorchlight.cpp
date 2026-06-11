// Fill out your copyright notice in the Description page of Project Settings.


#include "Sparta_Unreal_Master/Test/InteractionTest/MyTorchlight.h"
#include "TestMyInterface.h"
#include "Kismet/KismetSystemLibrary.h"

// Sets default values
AMyTorchlight::AMyTorchlight()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AMyTorchlight::BeginPlay()
{
	Super::BeginPlay();
	

	for (const TWeakObjectPtr<AActor>& Item : Items)
	{
		if (UKismetSystemLibrary::DoesImplementInterface(Item.Get(), UTestMyInterface::StaticClass()))
		{
			// Execute_OnFireDetected: 액터가 C++에서 구현했든 블루프린트에서 구현했든 상관없이 모두 호출 가능
			ITestMyInterface::Execute_OnFireDetected(Item.Get(), 100.f, FVector::ZeroVector);
		}
		/*
		// C++에서밖에 사용하지 못한다. 블루프린트에서만 추가한 인터페이스는 감지하지 못하고 nullptr을 반환한다.
		ITestMyInterface* MyInterface = Cast<ITestMyInterface>(Item.Get());

		if (MyInterface)
		{
			MyInterface->OnFireDetected(100.f, FVector::ZeroVector);
		}
		*/
	}
}

// Called every frame
void AMyTorchlight::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

