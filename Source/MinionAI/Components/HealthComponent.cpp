// Fill out your copyright notice in the Description page of Project Settings.


#include "HealthComponent.h"


// Sets default values for this component's properties
UHealthComponent::UHealthComponent()
{
	Health = MaxHealth;
}

void UHealthComponent::DealDamage(float DamageAmount)
{
	if (DamageAmount < 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("UHealthComponent::DealDamage - Damage cannot be negative"));
		return;
	}
	
	Health -= DamageAmount;
	
	OnHealthChanged.Broadcast(Health);
	
	if (Health <= 0)
	{
		Die();
	}
}

void UHealthComponent::Die()
{
	Health = 0;
	OnDied.Broadcast();
}
