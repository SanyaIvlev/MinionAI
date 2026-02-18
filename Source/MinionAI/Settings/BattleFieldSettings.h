// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Engine/DeveloperSettings.h"
#include "BattleFieldSettings.generated.h"

class AAIController;

UCLASS(Config=Game, DefaultConfig, meta=(DisplayName="Battle Field Settings"))
class MINIONAI_API UBattleFieldSettings : public UDeveloperSettings
{
	GENERATED_BODY()
	
public:
	UPROPERTY(Config, EditDefaultsOnly, Category="Lane Parameters",BlueprintReadOnly)
	int NumberOfLanes = 3;
	
	
	UPROPERTY(Config, EditDefaultsOnly, Category="Wave Parameters",BlueprintReadOnly)
	int NewWaveDelay = 15;
	
	UPROPERTY(Config, EditDefaultsOnly, Category="Wave Parameters",BlueprintReadOnly)
	int InitialWaveDelay = 0;
	
	UPROPERTY(Config, EditDefaultsOnly, Category="Wave Parameters",BlueprintReadOnly)
	int MinionsPerWave = 6;
	
	UPROPERTY(Config, EditDefaultsOnly, Category="Minion Parameters",BlueprintReadOnly)
	TSoftClassPtr<AAIController> MinionAIController;
	
	UPROPERTY(Config, EditDefaultsOnly, Category="Minion Parameters",BlueprintReadOnly)
	TSoftClassPtr<APawn> MinionAIPawn;
	
	
	
	static const UBattleFieldSettings* GetConfig();
	
	
	
	
	
	
	
	
	
};
