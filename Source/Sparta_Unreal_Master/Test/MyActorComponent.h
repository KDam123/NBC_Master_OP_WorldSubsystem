// component.h

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InteractionTest/TestMyInterface.h"
#include "MyActorComponent.generated.h"

//1대 다수의 형태로 블루프린트까지 지원하는 코드를 사용함
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FHealthDeadSignature, AController*, Instigator);
//데미지를 입었을때
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FHealthDamagedSignature, float, NewHealth, float, MaxHealth, float, HealthChange);


UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class SPARTA_UNREAL_MASTER_API UMyActorComponent : public UActorComponent, public ITestMyInterface
{
	GENERATED_BODY()

public:

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	virtual void OnMonsterKilledNotification_Implementation(int32 MonsterID) override;

	UMyActorComponent();

	UPROPERTY(BlueprintAssignable)
	FHealthDeadSignature OnHealthDead;

	UPROPERTY(BlueprintAssignable)
	FHealthDamagedSignature OnHealthDamaged;


protected:

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float _MaxHealth;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float _CurrentHealth;


	virtual void BeginPlay() override;

private:
	int32 CurrentQuestID = 100;   // 100마리 잡기 퀘스트 ID
	int32 CurrentKillCount = 0;   // 현재 달성도
	int32 TargetKillCount = 100;  // 목표 수치

	UFUNCTION()
	void DamageTake(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* Instigator, AActor* Causer);

};
