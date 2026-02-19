#include "MinionAICharacter.h"

void AMinionAICharacter::SetPawnColor(UMaterialInstance* PawnColor) const
{
	SkeletalMesh->SetMaterial(1, PawnColor);
}
