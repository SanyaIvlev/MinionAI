#include "WaveGenerator.h"

#include "BattleLane.h"
#include "MinionAI/AI/MinionAICharacter.h"
#include "MinionAI/AI/MinionAIController.h"
#include "MinionAI/AI/Waypoint.h"
#include "MinionAI/Settings/BattleFieldSettings.h"

void UWaveGenerator::Initialize(ABattleLane* BattleLane, UMaterialInstance* TeamMaterial)
{
	Lane = BattleLane;
	
	AWaypoint* StartingWaypoint = Lane->StartingWaypoint;
	SpawnLocation = StartingWaypoint->GetActorLocation();
	
	TeamColor = TeamMaterial;
	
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
		ACharacter* Character = World->SpawnActor<ACharacter>(PawnClass, SpawnLocation, FRotator(), SpawnParameters);
		
		AMinionAICharacter* MinionAICharacter = Cast<AMinionAICharacter>(Character);
		MinionAICharacter->SetPawnColor(TeamColor);
		
		AController* Controller = Character->GetController();
		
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
