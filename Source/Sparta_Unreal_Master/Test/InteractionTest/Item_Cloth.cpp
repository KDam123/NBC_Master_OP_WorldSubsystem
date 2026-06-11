// Fill out your copyright notice in the Description page of Project Settings.


#include "Sparta_Unreal_Master/Test/InteractionTest/Item_Cloth.h"
#include "Kismet/GameplayStatics.h" //스폰이나 사운드 재생할 때 필요한 헤더
#include "Particles/ParticleSystemComponent.h" //파티클 시스템 컴포넌트 헤더

void AItem_Cloth::OnFireDetected_Implementation(float Temperature, FVector HitLocation)
{
	//온도가 100도 이상이면 불이 붙는다고 가정
	if (FireEffect)
	{
		UGameplayStatics::SpawnEmitterAtLocation(
			GetWorld(),
			FireEffect,
			GetActorLocation(),
			GetActorRotation(),
			FVector(1.f)
		);
	}
}