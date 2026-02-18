#include "WaveGenerator.h"
#include "MinionAI/Settings/BattleFieldSettings.h"

void UWaveGenerator::Initialize(FVector SpawnPoint, ABattleLane* BattleLane)
{
	Lane = BattleLane;
	SpawnLocation = SpawnPoint;
	
	const UBattleFieldSettings* BattleFieldSettings = UBattleFieldSettings::GetConfig();
	ControllerClass = BattleFieldSettings->MinionAIController.LoadSynchronous();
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

void UWaveGenerator::GenerateNewLane()
{
	UWorld* World = GetWorld();
	
	for (int i = 0; i < MinionsPerWave; i++)
	{
		AAIController* MinionAIController = NewObject<AAIController>(this, ControllerClass);
		
		APawn* MinionAIPawn = World->SpawnActor<APawn>(PawnClass, SpawnLocation, FRotator(0,0,0));
	
		MinionAIController->Possess(MinionAIPawn);
	}
}

void UWaveGenerator::StopGenerating()
{
	UWorld* World = GetWorld();
	
	World->GetTimerManager().ClearTimer(WaveHandle);
}
