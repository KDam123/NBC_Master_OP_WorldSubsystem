#include "MyObjectPoolWorldSubsystem.h"
#include "PooledObject.h"

void UMyObjectPoolWorldSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
}

void UMyObjectPoolWorldSubsystem::Deinitialize()
{
	Super::Deinitialize();
}

void UMyObjectPoolWorldSubsystem::Broadcast_PoolerCleanup()
{
	OnPoolerCleanup.Broadcast();
}

AActor* UMyObjectPoolWorldSubsystem::GetPooledActor(FString Name)
{
	int PoolCount = Pools.Num();
	int CurrentPoolIndex = -1;

	for (int i = 0; i < PoolCount; i++)
	{
		if (PooledObjectData[i].ActorName == Name)
		{
			CurrentPoolIndex = i;
			break;
		}
	}

	if (CurrentPoolIndex == -1) { return nullptr; }

	int PooledObjectCount = Pools[CurrentPoolIndex].PooledObjects.Num();
	int FirstAvailable = -1;

	for (int i = 0; i < PooledObjectCount; i++)
	{
		if (Pools[CurrentPoolIndex].PooledObjects[i] != nullptr)
		{
			if (!Pools[CurrentPoolIndex].PooledObjects[i]->bIsPoolActive)
			{
				FirstAvailable = i;
				break;
			}
		}
		else
		{
			RegenItem(CurrentPoolIndex, i);
			FirstAvailable = i;
			break;
		}
	}

	if (FirstAvailable >= 0)
	{
		UPooledObject* ToReturn = Pools[CurrentPoolIndex].PooledObjects[FirstAvailable];
		ToReturn->bIsPoolActive = true;

		OnPoolerCleanup.AddUniqueDynamic(ToReturn, &UPooledObject::RecycleSelf);

		AActor* ToReturnActor = ToReturn->GetOwner();
		ToReturnActor->SetActorHiddenInGame(false);
		ToReturnActor->SetActorEnableCollision(true);
		ToReturnActor->SetActorTickEnabled(true);

		return ToReturnActor;
	}

	if (!PooledObjectData[CurrentPoolIndex].bCanGrow) { return nullptr; }

	FActorSpawnParameters SpawnParams;
	SpawnParams.Name = FName(FString::Printf(TEXT("%s"), *PooledObjectData[CurrentPoolIndex].ActorName));
	SpawnParams.NameMode = FActorSpawnParameters::ESpawnActorNameMode::Requested;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	AActor* SpawnedActor = GetWorld()->SpawnActor(PooledObjectData[CurrentPoolIndex].ActorTemplate, &FVector::ZeroVector, &FRotator::ZeroRotator, SpawnParams);
	if (!SpawnedActor) return nullptr;

#if WITH_EDITOR
	SpawnedActor->SetActorLabel(SpawnedActor->GetName());
#endif
	UPooledObject* PoolComp = NewObject<UPooledObject>(SpawnedActor);
	PoolComp->RegisterComponent();
	SpawnedActor->AddInstanceComponent(PoolComp);
	PoolComp->Init(this);
	Pools[CurrentPoolIndex].PooledObjects.Add(PoolComp);
	PoolComp->bIsPoolActive = true;
	OnPoolerCleanup.AddUniqueDynamic(PoolComp, &UPooledObject::RecycleSelf);

	return SpawnedActor;
}

void UMyObjectPoolWorldSubsystem::RecyclePooledObject(UPooledObject* PoolCompRef)
{
	if (!PoolCompRef) return;

	OnPoolerCleanup.RemoveDynamic(PoolCompRef, &UPooledObject::RecycleSelf);

	PoolCompRef->bIsPoolActive = false;
	AActor* ReturningActor = PoolCompRef->GetOwner();
	if (ReturningActor)
	{
		ReturningActor->SetActorHiddenInGame(true);
		ReturningActor->SetActorEnableCollision(false);
		ReturningActor->SetActorTickEnabled(false);
	}
}

void UMyObjectPoolWorldSubsystem::RecycleActor(AActor* PooledActor)
{
	if (!PooledActor) return;

	if (UPooledObject* PoolCompRef = Cast<UPooledObject>(PooledActor->GetComponentByClass(UPooledObject::StaticClass())))
	{
		RecyclePooledObject(PoolCompRef);
	}
}

void UMyObjectPoolWorldSubsystem::SetupPool()
{
	FActorSpawnParameters SpawnParams;
	for (int PoolIndex = 0; PoolIndex < PooledObjectData.Num(); PoolIndex++)
	{
		FSingleObjectPoolSubsystem CurrentPoolIndex;
		SpawnParams.Name = FName(FString::Printf(TEXT("%s"), *PooledObjectData[PoolIndex].ActorName));
		SpawnParams.NameMode = FActorSpawnParameters::ESpawnActorNameMode::Requested;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		for (int ObjectIndex = 0; ObjectIndex < PooledObjectData[PoolIndex].PoolSize; ObjectIndex++)
		{
			AActor* SpawnedActor = GetWorld()->SpawnActor(PooledObjectData[PoolIndex].ActorTemplate, &FVector::ZeroVector, &FRotator::ZeroRotator, SpawnParams);
			if (!SpawnedActor) continue;

#if WITH_EDITOR
			SpawnedActor->SetActorLabel(SpawnedActor->GetName());
#endif
			UPooledObject* PoolComp = NewObject<UPooledObject>(SpawnedActor);
			PoolComp->RegisterComponent();
			SpawnedActor->AddInstanceComponent(PoolComp);
			PoolComp->Init(this);

			CurrentPoolIndex.PooledObjects.Add(PoolComp);

			SpawnedActor->SetActorHiddenInGame(true);
			SpawnedActor->SetActorEnableCollision(false);
			SpawnedActor->SetActorTickEnabled(false);
		}
		Pools.Add(CurrentPoolIndex);
	}
}

void UMyObjectPoolWorldSubsystem::RegenItem(int32 PoolIndex, int32 PositionIndex)
{
	FActorSpawnParameters SpawnParams;
	SpawnParams.Name = FName(FString::Printf(TEXT("%s"), *PooledObjectData[PoolIndex].ActorName));
	SpawnParams.NameMode = FActorSpawnParameters::ESpawnActorNameMode::Requested;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	AActor* SpawnedActor = GetWorld()->SpawnActor(PooledObjectData[PoolIndex].ActorTemplate, &FVector::ZeroVector, &FRotator::ZeroRotator, SpawnParams);
	if (!SpawnedActor) return;

#if WITH_EDITOR
	SpawnedActor->SetActorLabel(SpawnedActor->GetName());
#endif

	UPooledObject* PoolComp = NewObject<UPooledObject>(SpawnedActor);
	PoolComp->RegisterComponent();
	SpawnedActor->AddInstanceComponent(PoolComp);
	PoolComp->Init(this);

	Pools[PoolIndex].PooledObjects.Insert(PoolComp, PositionIndex);
	SpawnedActor->SetActorHiddenInGame(true);
	SpawnedActor->SetActorEnableCollision(false);
	SpawnedActor->SetActorTickEnabled(false);
}
