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
	void Initialize(FVector SpawnPoint, ABattleLane* BattleLane);
	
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
	
	void GenerateNewLane();
	
private:
	TSubclassOf<AAIController> ControllerClass;
	TSubclassOf<APawn> PawnClass;
};
