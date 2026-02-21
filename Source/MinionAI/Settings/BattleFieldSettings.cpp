#include "BattleFieldSettings.h"

const UBattleFieldSettings* UBattleFieldSettings::GetConfig()
{
	return GetDefault<UBattleFieldSettings>();
}
