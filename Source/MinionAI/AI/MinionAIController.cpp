#include "MinionAIController.h"

void AMinionAIController::Initialize()
{	
	RunBehaviorTree(AIBehaviorTree);
	
	UE_LOG(LogTemp, Warning, TEXT("Minion AI Controller Started, Waypoints number: %d"), PathWaypoints.Num());
}

