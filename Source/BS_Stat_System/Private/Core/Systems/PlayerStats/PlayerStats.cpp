// Fill out your copyright notice in the Description page of Project Settings.

#include "Core/Systems/PlayerStats/PlayerStats.h"
#include "Blueprint/UserWidget.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"

// Sets default values for this component's properties
UPlayerStats::UPlayerStats()
{
	PrimaryComponentTick.bCanEverTick = false; //wont use this using delegate for updating UI

	//default Values
	mMaxHealth = 100;
	mMaxMana = 100;

	//setting lerping value defaults
	mTargetHealth = 0;
	mTargetMana = 0;
	mDisplayHealth = 0;
	mDisplayMana = 0;
	bIsLerpingHealth = false;
	bIsLerpingMana = false;

	//setting default xp values
	mCurrentXp = 0;
	mCurrentLevel = 1;
	mMaxXp = 100;
	mStatPoints = 0;
}

// Called when the game starts
void UPlayerStats::BeginPlay()
{
	Super::BeginPlay();

	//setting players health to max health on start *so we increase the max health later not the current health*
	mCurrentHealth = mMaxHealth;
	mCurrentMana = mMaxMana;

	mMaxXp = 100; //base value
	mCurrentXp = 0; //base value
	mCurrentLevel = 1; //base value

	//setting lerping values
	mDisplayHealth = mCurrentHealth;
	mTargetHealth = mCurrentHealth;
	mDisplayMana = mCurrentMana;
	mTargetMana = mCurrentMana;

	if (mPlayerStatWidgetClass) //creating the player widget and grabbing the player health and mana bars
	{
		APlayerController* PC = GetWorld()->GetFirstPlayerController();
		
		mPlayerStatWidget = CreateWidget<UUserWidget>(PC, mPlayerStatWidgetClass);
		if (mPlayerStatWidget)
		{
			mPlayerStatWidget->AddToViewport();

			mXpTextBox = Cast<UTextBlock>(mPlayerStatWidget->GetWidgetFromName("PlayerXpText"));
			mPlayerLevel = Cast<UTextBlock>(mPlayerStatWidget->GetWidgetFromName("PlayerLevel"));
			mHealthBar = Cast<UProgressBar>(mPlayerStatWidget->GetWidgetFromName("PlayerHealthBar"));
			mManaBar = Cast<UProgressBar>(mPlayerStatWidget->GetWidgetFromName("PlayerManaBar"));
			
			RefreshStatUI(mCurrentHealth, mCurrentMana);
			RefreshXpChange(mCurrentXp);
			RefreshLevelChange(mCurrentLevel);
			
			OnStatChangeCall.AddDynamic(this, &UPlayerStats::RefreshStatUI);
		}
	}
}

// Called every frame
void UPlayerStats::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

}

#pragma region Health/Mana changes
void UPlayerStats::OnHealthChange(float HealthToTake) // changing the players health
{
	mCurrentHealth -= HealthToTake;
	mCurrentHealth = FMath::Clamp(mCurrentHealth, 0,  mMaxHealth);
	if (mCurrentHealth <= 0)
	{
		UE_LOG(LogTemp, Error, TEXT("Player stats health less than zero, player has died"));
	}
	mTargetHealth = mCurrentHealth;

	if (!bIsLerpingHealth)
	{
		bIsLerpingHealth = true;
		GetWorld()->GetTimerManager().SetTimer(
		mHealthTimerHandle,
		this,
		&UPlayerStats::UpdateHealthLerp,
		0.016f, //60FPS
		true
		);
	}
}

void UPlayerStats::OnManaChange(float ManaToTake) //changing the players mana
{
	mCurrentMana -= ManaToTake;

	mCurrentMana = FMath::Clamp(mCurrentMana, 0,  mMaxMana);
	
	if (mCurrentMana <= 0)
	{
		UE_LOG(LogTemp, Error, TEXT("Player stats mana less than zero, player is out of mana"));
	}

	mTargetMana = mCurrentMana;
	
	if (!bIsLerpingMana)
	{
		bIsLerpingMana = true;
		GetWorld()->GetTimerManager().SetTimer(
		mManaTimerHandle,
		this,
		&UPlayerStats::UpdateManaLerp,
		0.016f, //60FPS
		true
		);
	}
}
#pragma endregion
#pragma region LerpingValue
void UPlayerStats::UpdateHealthLerp()
{
	mDisplayHealth = FMath::FInterpTo(mDisplayHealth, mTargetHealth, 0.016f, 2.0f);

	RefreshStatUI(mDisplayHealth, mDisplayMana);

	if (FMath::IsNearlyEqual(mDisplayHealth, mTargetHealth, 0.5))
	{
		mDisplayHealth = mTargetHealth;
		bIsLerpingHealth = false;
		GetWorld()->GetTimerManager().ClearTimer(mHealthTimerHandle);
	}
}

void UPlayerStats::UpdateManaLerp()
{
	mDisplayMana = FMath::FInterpTo(mDisplayMana, mTargetMana, 0.016f, 2.0f);

	RefreshStatUI(mDisplayHealth, mDisplayMana);

	if (FMath::IsNearlyEqual(mDisplayMana, mTargetMana, 0.5))
	{
		mDisplayMana = mTargetMana;
		bIsLerpingMana = false;
		GetWorld()->GetTimerManager().ClearTimer(mManaTimerHandle);
	}
}

#pragma endregion
#pragma region UIHandle
void UPlayerStats::RefreshStatUI(float HealthToChange, float ManaToChange) //setting values to a percent before sending them to the percent bar
{
	if (mHealthBar)
	{
		mHealthBar->SetPercent(HealthToChange / mMaxHealth);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Health bar is null"))
	}
	if (mManaBar)
	{
		mManaBar->SetPercent(ManaToChange / mMaxMana);
	}
}

void UPlayerStats::RefreshXpChange(int XpToChange)
{
	if (mXpTextBox)
	{
		FText currentXpText = FText::AsNumber(XpToChange);
		currentXpText = FText::Format(FText::FromString("Xp: {0} / {1}"), mCurrentXp, mMaxXp);
		mXpTextBox->SetText(currentXpText);
	}
}

void UPlayerStats::RefreshLevelChange(int LevelchangeToChange)
{
	if (mPlayerLevel)
	{
		FText currentLevelText = FText::AsNumber(LevelchangeToChange);
		currentLevelText = FText::Format(FText::FromString("Level: {0}"), LevelchangeToChange);
		mPlayerLevel->SetText(currentLevelText);
	}
}
#pragma endregion
void UPlayerStats::XpChange(int newExperience)
{
	mCurrentXp += newExperience;

	while (mCurrentXp >= mMaxXp) //to allow muiltple levels at once
	{
		int remainder = mCurrentXp - mMaxXp;
		LevelUp();
		mCurrentXp = remainder;
	}
	RefreshXpChange(mCurrentXp);
}

void UPlayerStats::LevelUp()
{
	mStatPoints++;
	mCurrentLevel++;
	mMaxXp += 125;
	RefreshLevelChange(mCurrentLevel);
}