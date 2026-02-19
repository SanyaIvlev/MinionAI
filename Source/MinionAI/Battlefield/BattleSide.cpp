#include "BattleSide.h"

#include "BattleLane.h"
#include "WaveGenerator.h"
#include "MinionAI/Settings/BattleFieldSettings.h"

void ABattleSide::BeginPlay()
{
	const UBattleFieldSettings* BattleFieldSettings = UBattleFieldSettings::GetConfig();
	
	UMaterialInstance* TeamMaterial = GetSideMaterial(BattleFieldSettings);
	
	FVector SideLocation = GetActorLocation();
	
	for (ABattleLane* Lane : Lanes)
	{
		UWaveGenerator* WaveGenerator = NewObject<UWaveGenerator>(this);
		WaveGenerators.Add(WaveGenerator);
		
		WaveGenerator->Initialize(Lane, TeamMaterial);
		WaveGenerator->StartGenerating();
	}
}

UMaterialInstance* ABattleSide::GetSideMaterial(const UBattleFieldSettings* Settings) const
{
	TSoftObjectPtr<UMaterialInstance> TeamMaterialSoftObject;
	
	switch (SideType)
	{
	case ESideType::None:
		TeamMaterialSoftObject = Settings->UnknownTeamMaterial;
		break;
		
	case ESideType::Light:
		TeamMaterialSoftObject = Settings->LightTeamMaterial;
		break;
	
	case ESideType::Dark:
		TeamMaterialSoftObject = Settings->DarkTeamMaterial;
		break;
	}

	return TeamMaterialSoftObject.LoadSynchronous();
}
