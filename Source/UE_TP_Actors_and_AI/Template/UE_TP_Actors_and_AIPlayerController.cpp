// Copyright Epic Games, Inc. All Rights Reserved.


#include "UE_TP_Actors_and_AIPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "InputMappingContext.h"
#include "UE_TP_Actors_and_AICameraManager.h"
#include "Blueprint/UserWidget.h"
#include "UE_TP_Actors_and_AI.h"
#include "Widgets/Input/SVirtualJoystick.h"

AUE_TP_Actors_and_AIPlayerController::AUE_TP_Actors_and_AIPlayerController()
{
	// set the player camera manager class
	PlayerCameraManagerClass = AUE_TP_Actors_and_AICameraManager::StaticClass();
}

void AUE_TP_Actors_and_AIPlayerController::BeginPlay()
{
	Super::BeginPlay();

	
	// only spawn touch controls on local player controllers
	if (SVirtualJoystick::ShouldDisplayTouchInterface() && IsLocalPlayerController())
	{
		// spawn the mobile controls widget
		MobileControlsWidget = CreateWidget<UUserWidget>(this, MobileControlsWidgetClass);

		if (MobileControlsWidget)
		{
			// add the controls to the player screen
			MobileControlsWidget->AddToPlayerScreen(0);

		} else {

			UE_LOG(LogUE_TP_Actors_and_AI, Error, TEXT("Could not spawn mobile controls widget."));

		}

	}
}

void AUE_TP_Actors_and_AIPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	// only add IMCs for local player controllers
	if (IsLocalPlayerController())
	{
		// Add Input Mapping Context
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			for (UInputMappingContext* CurrentContext : DefaultMappingContexts)
			{
				Subsystem->AddMappingContext(CurrentContext, 0);
			}

			// only add these IMCs if we're not using mobile touch input
			if (!SVirtualJoystick::ShouldDisplayTouchInterface())
			{
				for (UInputMappingContext* CurrentContext : MobileExcludedMappingContexts)
				{
					Subsystem->AddMappingContext(CurrentContext, 0);
				}
			}
		}
	}
	
}
