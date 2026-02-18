#include "BattleSide.h"

#include "BattleLane.h"
#include "WaveGenerator.h"
#include "MinionAI/Settings/BattleFieldSettings.h"

void ABattleSide::BeginPlay()
{
	const UBattleFieldSettings* BattleFieldSettings = UBattleFieldSettings::GetConfig();
	
	FVector SideLocation = GetActorLocation();
	
	for (ABattleLane* Lane : Lanes)
	{
		UWaveGenerator* WaveGenerator = NewObject<UWaveGenerator>(this);
		WaveGenerators.Add(WaveGenerator);
		
		WaveGenerator->Initialize(SideLocation, Lane);
		WaveGenerator->StartGenerating();
	}
}
