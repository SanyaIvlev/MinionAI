#include "MinionAIController.h"

void AMinionAIController::Initialize(int ControllerTeamID)
{	
	TeamID = ControllerTeamID;
	
	RunBehaviorTree(AIBehaviorTree);
	
	UE_LOG(LogTemp, Warning, TEXT("Minion AI Controller Started, Waypoints number: %d"), PathWaypoints.Num());
}

FGenericTeamId AMinionAIController::GetGenericTeamId() const
{
	return TeamID;
}


