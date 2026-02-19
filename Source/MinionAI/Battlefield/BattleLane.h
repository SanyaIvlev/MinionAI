// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BattleLane.generated.h"

class AWaypoint;

UCLASS()
class MINIONAI_API ABattleLane : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite) 
	AWaypoint* StartingWaypoint;
	
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite) 
	TArray<AWaypoint*> Waypoints;
};
