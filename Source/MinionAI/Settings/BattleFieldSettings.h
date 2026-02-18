// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "BattleFieldSettings.generated.h"

/**
 * 
 */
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
	int InitalWaveDelay = 0;
	
	const UBattleFieldSettings* GetConfig();
	
	
	
	
	
	
	
	
	
};
