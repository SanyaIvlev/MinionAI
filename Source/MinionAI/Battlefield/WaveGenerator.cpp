// Fill out your copyright notice in the Description page of Project Settings.


#include "WaveGenerator.h"

void UWaveGenerator::Initialize(ABattleLane* BattleLane)
{
	Lane = BattleLane;
}

void UWaveGenerator::StartGenerating()
{
	UWorld* World = GetWorld();
	
	World->GetTimerManager().SetTimer(
		WaveHandle,
		this,
		&UWaveGenerator::GenerateNewLane,
		1,
		true,
		0
		); // TODO: settings
}

void UWaveGenerator::GenerateNewLane()
{
	// TODO
}

void UWaveGenerator::StopGenerating()
{
	UWorld* World = GetWorld();
	
	World->GetTimerManager().ClearTimer(WaveHandle);
}
