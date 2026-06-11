#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "PooledObjectData.h"
#include "MyObjectPoolWorldSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FPoolerCleanupSignature);

USTRUCT(BlueprintType)
struct FSingleObjectPoolSubsystem
{
	GENERATED_BODY()

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly)
	TArray<TObjectPtr<class UPooledObject>> PooledObjects;
};

UCLASS()
class SPARTA_UNREAL_MASTER_API UMyObjectPoolWorldSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	// 월드가 시작되고 닫힐 때 자동으로 호출되는 서브시스템 전용 생명주기 함수
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	UPROPERTY()
	FPoolerCleanupSignature OnPoolerCleanup;

	UFUNCTION(BlueprintCallable, Category = "Object Pool")
	void Broadcast_PoolerCleanup();

	UFUNCTION(BlueprintCallable, Category = "Object Pool")
	AActor* GetPooledActor(FString Name);

	UFUNCTION(BlueprintCallable, Category = "Object Pool")
	void RecyclePooledObject(class UPooledObject* PoolCompRef);

	UFUNCTION(BlueprintCallable, Category = "Object Pool")
	void RecycleActor(AActor* PooledActor);

	UFUNCTION(BlueprintCallable, Category = "Object Pool")
	void SetupPool();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Object Pool")
	TArray<FPooledObjectData> PooledObjectData;

protected:
	// 만들어 둔 액터에 붙어있는 컴포넌트를 모아둔 장소
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Object Pool")
	TArray<FSingleObjectPoolSubsystem> Pools;

private:
	void RegenItem(int32 PoolIndex, int32 PositionIndex);
};
