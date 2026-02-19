// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Engine/DeveloperSettings.h"
#include "BattleFieldSettings.generated.h"

class AMinionAIController;
class AMinionAICharacter;
class AAIController;

UCLASS(Config=Game, DefaultConfig, meta=(DisplayName="Battle Field Settings"))
class MINIONAI_API UBattleFieldSettings : public UDeveloperSettings
{
	GENERATED_BODY()
	
public:
	UPROPERTY(Config, EditDefaultsOnly, Category="Wave Parameters",BlueprintReadOnly)
	int NewWaveDelay = 15;
	
	UPROPERTY(Config, EditDefaultsOnly, Category="Wave Parameters",BlueprintReadOnly)
	int InitialWaveDelay = 0;
	
	UPROPERTY(Config, EditDefaultsOnly, Category="Wave Parameters",BlueprintReadOnly)
	int MinionsPerWave = 6;
	
	UPROPERTY(Config, EditDefaultsOnly, Category="Minion Parameters",BlueprintReadOnly)
	TSoftClassPtr<AMinionAICharacter> MinionAIPawn;
	
	UPROPERTY(Config, EditDefaultsOnly, Category="Minion Parameters",BlueprintReadOnly)
	TSoftClassPtr<AMinionAIController> MinionAIController;
	
	UPROPERTY(Config, EditAnywhere, Category="Team Parameters", BlueprintReadOnly)
	TSoftObjectPtr<UMaterialInstance> LightTeamMaterial;
	
	UPROPERTY(Config, EditAnywhere, Category="Team Parameters", BlueprintReadOnly)
	TSoftObjectPtr<UMaterialInstance> DarkTeamMaterial;
	
	UPROPERTY(Config, EditAnywhere, Category="Team Parameters", BlueprintReadOnly)
	TSoftObjectPtr<UMaterialInstance> UnknownTeamMaterial;
	
	
	
	static const UBattleFieldSettings* GetConfig();
	
	
	
	
	
	
	
	
	
};
