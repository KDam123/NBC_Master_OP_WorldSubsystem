#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Sparta_Unreal_Master/Test/InteractionTest/ItemBase.h"

//인터페이스의 헤더 넣어주기
#include "TestMyInterface.h"

#include "Item_Wood.generated.h"
/**

 * 
 */
UCLASS()
class SPARTA_UNREAL_MASTER_API AItem_Wood : public AItemBase, public ITestMyInterface
{
	GENERATED_BODY()
	
public:
	void OnFireDetected_Implementation(float Temperature, FVector HitLocation);

protected:
	UPROPERTY(EditAnywhere, Category = "Effects")
	TObjectPtr<class UParticleSystem> FireEffect;


};
