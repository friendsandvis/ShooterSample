// Fill out your copyright notice in the Description page of Project Settings.


#include "ShooterHUDWidget.h"

void UShooterHUDWidget::UpdateHealthBar(float healthPercent)
{
	if (IsValid(healthBar) && healthPercent >= 0.0f && healthPercent <= 1.0f)
	{
		healthBar->SetPercent(healthPercent);
	}
}