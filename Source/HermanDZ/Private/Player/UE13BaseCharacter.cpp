// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/UE13BaseCharacter.h"

// Sets default values
AUE13BaseCharacter::AUE13BaseCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AUE13BaseCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AUE13BaseCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AUE13BaseCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

