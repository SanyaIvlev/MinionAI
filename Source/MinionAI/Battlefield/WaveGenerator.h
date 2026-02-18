// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "WaveGenerator.generated.h"

class ABattleLane;

UCLASS()
class MINIONAI_API UWaveGenerator : public UObject
{
	GENERATED_BODY()
	
public:
	void Initialize(ABattleLane* BattleLane);
	
	void StartGenerating();
	
	void StopGenerating();
	
protected:
	UPROPERTY()
	ABattleLane* Lane;
	
	UPROPERTY()
	FTimerHandle WaveHandle;
	
	void GenerateNewLane();
};
