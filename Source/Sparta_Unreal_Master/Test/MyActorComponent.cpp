// Component.cpp


#include "MyActorComponent.h"

UMyActorComponent::UMyActorComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

	_MaxHealth = 100.f;
}


void UMyActorComponent::BeginPlay()
{
	Super::BeginPlay();

	_CurrentHealth = _MaxHealth;
	//신호 받기!!
	GetOwner()->OnTakeAnyDamage.AddDynamic(this, &UMyActorComponent::DamageTake);

}

void UMyActorComponent::DamageTake(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* Instigator, AActor* Causer)
{
	float FinalDamage = FMath::Min(Damage, _CurrentHealth);
	_CurrentHealth -= FinalDamage;

	OnHealthDamaged.Broadcast(_CurrentHealth, _MaxHealth, FinalDamage);
	if (_CurrentHealth == 0.f)
	{
		//신호 주기!!
		OnHealthDead.Broadcast(Instigator);
	}

}


void UMyActorComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	GEngine->AddOnScreenDebugMessage(-1, 0.f, FColor::Green, FString::Printf(TEXT("HP : %f"), _CurrentHealth));
}

// TestMyInterface를 상속 받은 후 가상 함수를 구현. 
// 이후 게임 스테이트나 몬스터 사망 로직쪽에 
// ITestMyInterface::Execute_OnMonsterKilledNotification(HealthAndQuestComp, 100);
// 이런식으로 인터페이스 함수를 실행하면 될 것 같은데 정확하게 어떻게 해야하는지는 모르겠습니다.....
void UMyActorComponent::OnMonsterKilledNotification_Implementation(int32 MonsterID)
{
	if (CurrentQuestID == 100 && MonsterID == 100)
	{
		CurrentKillCount = FMath::Clamp(CurrentKillCount + 1, 0, TargetKillCount);

		// 화면이나 로그에 퀘스트 달성도 출력
		GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Cyan,
			FString::Printf(TEXT("파티 공유 퀘스트 갱신! 현재: %d / %d"), CurrentKillCount, TargetKillCount));
	}
}

