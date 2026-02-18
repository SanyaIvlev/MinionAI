// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BattleSide.generated.h"

class UWaveGenerator;
class ABattleLane;

UCLASS()
class MINIONAI_API ABattleSide : public AActor
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	TArray<ABattleLane*> Lanes;
	
	UPROPERTY()
	TArray<UWaveGenerator*> WaveGenerators;

};
