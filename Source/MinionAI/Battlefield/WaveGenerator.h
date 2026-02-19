#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "WaveGenerator.generated.h"

class AMinionAIController;
class AMinionAICharacter;
enum class ESideType : uint8;
class AAIController;
class UBattleFieldSettings;
class ABattleLane;

UCLASS()
class MINIONAI_API UWaveGenerator : public UObject
{
	GENERATED_BODY()
	
public:
	void Initialize(ABattleLane* BattleLane, ESideType SideType);
	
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
	
	UPROPERTY(BlueprintReadOnly)
	int TeamID;
	
	void GenerateNewLane() const;
	
private:
	TSubclassOf<AMinionAICharacter> PawnClass;
	TSubclassOf<AMinionAIController> ControllerClass;
	
	
	UMaterialInstance* GetSideMaterial(ESideType SideType, const UBattleFieldSettings* Settings) const;
	int GetTeamID(ESideType SideType) const;
};
