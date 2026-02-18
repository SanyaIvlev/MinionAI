// Fill out your copyright notice in the Description page of Project Settings.


#include "BattleFieldSettings.h"

const UBattleFieldSettings* UBattleFieldSettings::GetConfig()
{
	return GetDefault<UBattleFieldSettings>();
}
