#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "WaveGenerator.generated.h"

class AAIController;
class UBattleFieldSettings;
class ABattleLane;

UCLASS()
class MINIONAI_API UWaveGenerator : public UObject
{
	GENERATED_BODY()
	
public:
	void Initialize(ABattleLane* BattleLane, UMaterialInstance* TeamColor);
	
	void StartGenerating();
	
	void StopGenerating();
	
protected:
	UPROPERTY()
	FVector SpawnLocation;
	
	UPROPERTY()
	ABattleLane* Lane;
	
	UPROPERTY()
	FTimerHandle WaveHandle;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	int MinionsPerWave;
	
	UPROPERTY()
	UMaterialInstance* TeamColor;
	
	void GenerateNewLane() const;
	
private:
	TSubclassOf<APawn> PawnClass;
};
