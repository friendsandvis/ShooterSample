// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/ProgressBar.h"
#include "ShooterHUDWidget.generated.h"

class UTextBlock;
/**
 * 
 */
UCLASS()
class SHOOTERSAMPLE_API UShooterHUDWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	void UpdateHealthBar(float healthPercent);
protected:
	UPROPERTY(meta = (BindWidgetOptional))
	UProgressBar* healthBar;
};
