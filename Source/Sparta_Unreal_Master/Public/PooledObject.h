#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PooledObject.generated.h"

// 💡 오타 수정: Blueprint32SpawnableComponent -> BlueprintSpawnableComponent
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class SPARTA_UNREAL_MASTER_API UPooledObject : public UActorComponent
{
	GENERATED_BODY()

public:
	// 💡 주소록 변경: 이제 액터가 아니라 월드 서브시스템 주소를 받습니다.
	void Init(class UMyObjectPoolWorldSubsystem* Owner);

	UFUNCTION(BlueprintCallable, Category = "Object Pool")
	void RecycleSelf();

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Object Pool")
	bool bIsPoolActive;

private:
	// 💡 저장소 변경: 월드 서브시스템의 주소를 기억할 포인터 변수입니다.
	UPROPERTY()
	TObjectPtr<class UMyObjectPoolWorldSubsystem> ObjectPool;

	virtual void OnComponentDestroyed(bool bDestroyingHierarchy) override;
};
