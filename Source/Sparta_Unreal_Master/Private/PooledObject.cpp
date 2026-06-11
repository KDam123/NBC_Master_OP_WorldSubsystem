#include "PooledObject.h"
// 💡 헤더 매칭: 액터 헤더 대신 새로 만든 월드 서브시스템 헤더를 인클루드합니다.
#include "MyObjectPoolWorldSubsystem.h" 

void UPooledObject::Init(UMyObjectPoolWorldSubsystem* Owner)
{
	bIsPoolActive = false;
	ObjectPool = Owner;
}

void UPooledObject::RecycleSelf()
{
	// 💡 서브시스템아, 나 다 썼으니까 회수해줘! 라고 요청합니다.
	if (ObjectPool)
	{
		ObjectPool->RecyclePooledObject(this);
	}
}

void UPooledObject::OnComponentDestroyed(bool bDestroyingHierarchy)
{
	// 💡 컴포넌트가 파괴될 때 서브시스템의 델리게이트 청소 명단에서 나를 안전하게 제외합니다.
	if (ObjectPool)
	{
		ObjectPool->OnPoolerCleanup.RemoveDynamic(this, &UPooledObject::RecycleSelf);
	}

	Super::OnComponentDestroyed(bDestroyingHierarchy);
}
