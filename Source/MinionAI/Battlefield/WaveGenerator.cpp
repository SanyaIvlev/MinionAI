#include "WaveGenerator.h"

#include "BattleLane.h"
#include "BattleSide.h"
#include "MinionAI/AI/MinionAICharacter.h"
#include "MinionAI/AI/MinionAIController.h"
#include "MinionAI/AI/Waypoint.h"
#include "MinionAI/Settings/BattleFieldSettings.h"

void UWaveGenerator::Initialize(ABattleLane* BattleLane, ESideType SideType)
{
	Lane = BattleLane;
	
	AWaypoint* StartingWaypoint = Lane->StartingWaypoint;
	SpawnLocation = StartingWaypoint->GetActorLocation();
	
	const UBattleFieldSettings* BattleFieldSettings = UBattleFieldSettings::GetConfig();
	
	PawnClass = BattleFieldSettings->MinionAIPawn.LoadSynchronous();
	ControllerClass = BattleFieldSettings->MinionAIController.LoadSynchronous();
	MinionsPerWave = BattleFieldSettings->MinionsPerWave;
	
	UMaterialInstance* TeamMaterial = GetSideMaterial(SideType, BattleFieldSettings);
	TeamColor = TeamMaterial;
	
	TeamID = GetTeamID(SideType);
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
		AMinionAIController* Controller = World->SpawnActorDeferred<AMinionAIController>(ControllerClass, FTransform());
		Controller->Initialize(TeamID, Lane->Waypoints);
		
		AMinionAICharacter* Character = World->SpawnActor<AMinionAICharacter>(PawnClass, SpawnLocation, FRotator(), SpawnParameters);
		Character->SetTeamID(TeamID);
		Character->SetPawnColor(TeamColor);
		
		Controller->Possess(Character);
		
		Controller->FinishSpawning(FTransform());
	}
}

void UWaveGenerator::StopGenerating()
{
	UWorld* World = GetWorld();
	
	World->GetTimerManager().ClearTimer(WaveHandle);
}


UMaterialInstance* UWaveGenerator::GetSideMaterial(ESideType SideType, const UBattleFieldSettings* Settings) const
{
	TSoftObjectPtr<UMaterialInstance> TeamMaterialSoftObject;
	
	switch (SideType)
	{
		case ESideType::None:
			TeamMaterialSoftObject = Settings->UnknownTeamMaterial;
			break;
			
		case ESideType::Light:
			TeamMaterialSoftObject = Settings->LightTeamMaterial;
			break;
		
		case ESideType::Dark:
			TeamMaterialSoftObject = Settings->DarkTeamMaterial;
			break;
	}

	return TeamMaterialSoftObject.LoadSynchronous();
}

int UWaveGenerator::GetTeamID(ESideType SideType) const
{
	switch (SideType)
	{
		case ESideType::None:
			return 0;
		
		case ESideType::Light:
			return 1;
		
		case ESideType::Dark:
		    return 2;
	}
	
	return 0;
}
