// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Controller.h"
#include "UE13BaseController.generated.h"


class UInputMappingContext;


/**
 * 
 */
UCLASS()
class HERMANDZ_API AUE13BaseController : public APlayerController
{
	GENERATED_BODY()

	// METHOD

protected:

	/** Gameplay initialization */
	virtual void BeginPlay() override;

	/** Input mapping context setup */
	virtual void SetupInputComponent() override;


	//PROPERTIES

protected:

	/** Mapping Contexts */
	UPROPERTY(EditAnywhere, Category = "Input|Input Mappings")
	TArray<UInputMappingContext*> DefaultMappingContexts;
};
