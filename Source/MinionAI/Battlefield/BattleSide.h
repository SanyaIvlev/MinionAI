// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BattleSide.generated.h"

class UBattleFieldSettings;
class UWaveGenerator;
class ABattleLane;

UENUM(BlueprintType)
enum class ESideType : uint8
{
	None,
	Light,
	Dark,
};

UCLASS()
class MINIONAI_API ABattleSide : public AActor
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite)
	ESideType SideType = ESideType::None;
	
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite)
	TArray<ABattleLane*> Lanes;
	
	UPROPERTY()
	TArray<UWaveGenerator*> WaveGenerators;
	
	virtual void BeginPlay() override;
private:
	UMaterialInstance* GetSideMaterial(const UBattleFieldSettings* Settings) const;

};
