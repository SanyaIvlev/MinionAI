#include "BattleSide.h"

#include "BattleLane.h"
#include "WaveGenerator.h"

void ABattleSide::BeginPlay()
{	
	for (ABattleLane* Lane : Lanes)
	{
		UWaveGenerator* WaveGenerator = NewObject<UWaveGenerator>(this);
		WaveGenerators.Add(WaveGenerator);
		
		WaveGenerator->Initialize(Lane, SideType) ;
		WaveGenerator->StartGenerating();
	}
}
