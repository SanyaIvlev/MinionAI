#include "MinionAIController.h"

void AMinionAIController::Initialize(int ControllerTeamID, TArray<AWaypoint*> Waypoints)
{	
	TeamID = ControllerTeamID;
	PathWaypoints = Waypoints;
}

FGenericTeamId AMinionAIController::GetGenericTeamId() const
{
	return TeamID;
}


