#include "MinionAIController.h"

void AMinionAIController::BeginPlay()
{
	Super::BeginPlay();
	
	RunBehaviorTree(AIBehaviorTree);
}

