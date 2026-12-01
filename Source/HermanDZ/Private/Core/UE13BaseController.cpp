// Fill out your copyright notice in the Description page of Project Settings.


#include "Core/UE13BaseController.h"
#include "EnhancedInputSubsystems.h"


//
void AUE13BaseController::BeginPlay()
{
	Super::BeginPlay();


}

//
void AUE13BaseController::SetupInputComponent()
{
	Super::SetupInputComponent();


	if (!IsLocalPlayerController())
		return;

	UEnhancedInputLocalPlayerSubsystem* Subsystem =
		ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());

	if (Subsystem)
	{
		for (UInputMappingContext* CurrentContext : DefaultMappingContexts)
		{
			Subsystem->AddMappingContext(CurrentContext, 0);
		}

	}
}
