// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PlayerStats.generated.h"


class UTextBlock;
class UProgressBar;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnStatChange, float, HealthChange, float, ManaChange);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnXpChange, int, XpChange);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLevelChange, int, Levelchange);
UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class UPlayerStats : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UPlayerStats();

	//==================================================================================================================
	//Player Stat Ui Delegates
	//==================================================================================================================
	
	UPROPERTY(BlueprintAssignable, Category = "Player | PlayerStats") FOnStatChange OnStatChangeCall; //delegate for changing the Health and mana bar
	UPROPERTY(BlueprintAssignable, Category = "Player | PlayerStats") FOnXpChange OnXpChangeCall;
	UPROPERTY(BlueprintAssignable, Category = "Player | PlayerStats") FOnLevelChange OnLevelChange;
protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	//==================================================================================================================
	//functions
	//==================================================================================================================
	UFUNCTION(BlueprintCallable) void OnHealthChange(float HealthToTake);
	UFUNCTION(BlueprintCallable) void OnManaChange(float ManaToTake);
	UFUNCTION(BlueprintCallable) void RefreshStatUI(float HealthToChange, float ManaToChange);
	UFUNCTION(BlueprintCallable) void RefreshXpChange(int XpToChange);
	UFUNCTION(BlueprintCallable) void RefreshLevelChange(int LevelchangeToChange);

	UFUNCTION() void UpdateHealthLerp();
	UFUNCTION() void UpdateManaLerp();

	//Xp functions
	UFUNCTION(BlueprintCallable) void XpChange(int newExperience);
	UFUNCTION() void LevelUp();

	//==================================================================================================================
	//Health and mana variables
	//==================================================================================================================
	UPROPERTY(EditDefaultsOnly, Category = "Player | PlayerStats") float mCurrentHealth = 0;
	UPROPERTY(EditDefaultsOnly, Category = "Player | PlayerStats") float mMaxHealth = 0;
	UPROPERTY(EditDefaultsOnly, Category = "Player | PlayerStats") float mCurrentMana = 0;
	UPROPERTY(EditDefaultsOnly, Category = "Player | PlayerStats") float mMaxMana = 0;

	//==================================================================================================================
	//Health and mana variables for lerping
	//==================================================================================================================
	UPROPERTY() float mTargetHealth;
	UPROPERTY() float mDisplayHealth;
	UPROPERTY() bool bIsLerpingHealth;
	UPROPERTY() FTimerHandle mHealthTimerHandle;
	
	UPROPERTY() float mTargetMana;
	UPROPERTY() float mDisplayMana;
	UPROPERTY() bool bIsLerpingMana;
	UPROPERTY() FTimerHandle mManaTimerHandle;
	
	//==================================================================================================================
	//Player set stats
	//==================================================================================================================
	UPROPERTY(EditDefaultsOnly, Category = "Player | PlayerStats") int mCurrentStrength = 0;
	UPROPERTY(EditDefaultsOnly, Category = "Player | PlayerStats") int mCurrentSpeed = 0;
	
	//==================================================================================================================
	//Player Stat Ui
	//==================================================================================================================
	UPROPERTY(EditDefaultsOnly, Category = "Player | PlayerStats") UUserWidget* mPlayerStatWidget;
	UPROPERTY(EditDefaultsOnly, Category = "Player | PlayerStats") TSubclassOf<UUserWidget> mPlayerStatWidgetClass;
	UPROPERTY() UProgressBar* mHealthBar;
	UPROPERTY() UProgressBar* mManaBar;
	UPROPERTY() UTextBlock* mXpTextBox;
	UPROPERTY() UTextBlock* mPlayerLevel;

	//==================================================================================================================
	//Player XP stats
	//==================================================================================================================
	UPROPERTY(EditDefaultsOnly, Category = "Player | PlayerStats") int mCurrentXp = 0;
	UPROPERTY(EditDefaultsOnly, Category = "Player | PlayerStats") int mMaxXp = 0;
	UPROPERTY(EditDefaultsOnly, Category = "Player | PlayerStats") int mCurrentLevel = 0;
	UPROPERTY(EditDefaultsOnly, Category = "Player | PlayerStats") int mStatPoints = 0;
};
