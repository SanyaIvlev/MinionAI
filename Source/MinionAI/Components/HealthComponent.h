// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HealthComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FDeathEvent);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FHealthChange, float, NewHealth);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class MINIONAI_API UHealthComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Health;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxHealth = 100;
	
	UPROPERTY(BlueprintAssignable)
	FHealthChange OnHealthChanged;
	
	UPROPERTY(BlueprintAssignable)
	FDeathEvent OnDied;
	
	UHealthComponent();
	
	UFUNCTION(BlueprintCallable)
	void DealDamage(float DamageAmount);
	
	UFUNCTION(BlueprintCallable)
	void Die();

};
