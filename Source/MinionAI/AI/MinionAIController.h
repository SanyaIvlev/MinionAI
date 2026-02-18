// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "MinionAIController.generated.h"

class AWaypoint;

UCLASS()
class MINIONAI_API AMinionAIController : public AAIController
{
	GENERATED_BODY()

public:
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite)
	UBehaviorTree* AIBehaviorTree;
	
	UPROPERTY()
	TArray<AWaypoint*> PathWaypoints;
	
protected:
	virtual void BeginPlay() override;
};
