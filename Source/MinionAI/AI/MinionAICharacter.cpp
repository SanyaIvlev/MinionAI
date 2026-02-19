#include "MinionAICharacter.h"

#include "MinionAIController.h"

void AMinionAICharacter::SetPawnColor(UMaterialInstance* PawnColor) const
{
	SkeletalMesh->SetMaterial(1, PawnColor);
}

void AMinionAICharacter::SetTeamID(int ID)
{
	TeamID = ID;
}

FGenericTeamId AMinionAICharacter::GetGenericTeamId() const
{
	return TeamID;
}
