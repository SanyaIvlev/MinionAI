// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GenericTeamAgentInterface.h"
#include "GameFramework/Character.h"
#include "MinionAICharacter.generated.h"

UCLASS()
class MINIONAI_API AMinionAICharacter : public ACharacter, public IGenericTeamAgentInterface
{
	GENERATED_BODY()
	
public:
	void SetPawnColor(UMaterialInstance* PawnColor) const;
	void SetTeamID(int ID);
	
protected:
	int TeamID;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	int TeamMaterialLayer = 1;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	USkeletalMeshComponent* SkeletalMesh;
	
	virtual FGenericTeamId GetGenericTeamId() const override;
};
