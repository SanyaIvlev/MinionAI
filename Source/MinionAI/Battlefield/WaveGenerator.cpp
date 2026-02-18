#include "WaveGenerator.h"

#include "BattleLane.h"
#include "MinionAI/AI/MinionAIController.h"
#include "MinionAI/Settings/BattleFieldSettings.h"

void UWaveGenerator::Initialize(FVector SpawnPoint, ABattleLane* BattleLane)
{
	Lane = BattleLane;
	SpawnLocation = SpawnPoint;
	
	const UBattleFieldSettings* BattleFieldSettings = UBattleFieldSettings::GetConfig();
	PawnClass = BattleFieldSettings->MinionAIPawn.LoadSynchronous();
	
	MinionsPerWave = BattleFieldSettings->MinionsPerWave;
}

void UWaveGenerator::StartGenerating()
{
	const UBattleFieldSettings* BattleFieldSettings = UBattleFieldSettings::GetConfig();
	
	UObject* Outer = GetOuter();
	UWorld* World = Outer->GetWorld();
	
	if (World == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("UWaveGenerator::StartGenerating: World not found"));
		return;
	}
	
	World->GetTimerManager().SetTimer(
		WaveHandle,
		this,
		&UWaveGenerator::GenerateNewLane,
		BattleFieldSettings->NewWaveDelay,
		true,
		BattleFieldSettings->InitialWaveDelay
		);
}

void UWaveGenerator::GenerateNewLane() const
{
	UWorld* World = GetWorld();
	
	FActorSpawnParameters SpawnParameters = FActorSpawnParameters();
	SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
	
	for (int i = 0; i < MinionsPerWave; i++)
	{		
		APawn* MinionAIPawn = World->SpawnActor<APawn>(PawnClass, SpawnLocation, FRotator(), SpawnParameters);
		
		AController* Controller = MinionAIPawn->GetController();
		
		if (Controller == nullptr)
		{
			return;
		}
		
		AMinionAIController* MinionAIController = Cast<AMinionAIController>(Controller);
		
		if (MinionAIController == nullptr)
		{
			return;
		}
		
		MinionAIController->PathWaypoints = Lane->Waypoints;
		
		MinionAIController->Initialize();
	}
}

void UWaveGenerator::StopGenerating()
{
	UWorld* World = GetWorld();
	
	World->GetTimerManager().ClearTimer(WaveHandle);
}
