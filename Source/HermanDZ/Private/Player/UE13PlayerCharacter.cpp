#include "Player/UE13PlayerCharacter.h"
#include "EnhancedInputComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/SpringArmComponent.h"


//

AUE13PlayerCharacter::AUE13PlayerCharacter()
{
	// First Person Mesh
	FirstPersonMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("First Person Mesh"));

	FirstPersonMesh->SetupAttachment(GetMesh());
	FirstPersonMesh->SetOnlyOwnerSee(true);
	FirstPersonMesh->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::FirstPerson;
	FirstPersonMesh->SetCollisionProfileName(FName("NoCollision"));

	// Spring Arm
	SpringArmComponent = CreateDefaultSubobject<USpringArmComponent>(TEXT("Spring Arm"));
	SpringArmComponent->SetupAttachment(GetCapsuleComponent());

	SpringArmComponent->SetRelativeRotation(FRotator::ZeroRotator);

	SpringArmComponent->TargetArmLength = 0.0f;
	SpringArmComponent->bUsePawnControlRotation = true;
	SpringArmComponent->bDoCollisionTest = false;

	// First Person Camera
	FirstPersonCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("First Person Camera"));
	FirstPersonCameraComponent->SetupAttachment(SpringArmComponent);

	FirstPersonCameraComponent->SetRelativeRotation(FRotator::ZeroRotator);
	SpringArmComponent->SetRelativeLocation(FVector(0.0f, 0.0f, 64.0f));

	FirstPersonCameraComponent->bUsePawnControlRotation = false;
	FirstPersonCameraComponent->bEnableFirstPersonFieldOfView = true;
	FirstPersonCameraComponent->bEnableFirstPersonScale = true;
	FirstPersonCameraComponent->FirstPersonFieldOfView = 120.0f;
	FirstPersonCameraComponent->FirstPersonScale = 0.6f;
}


//
void AUE13PlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent);

	if (EnhancedInputComponent)
	{
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &AUE13PlayerCharacter::DoJumpStart);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &AUE13PlayerCharacter::DoJumpEnd);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AUE13PlayerCharacter::MoveInput);

		// Looking/Aiming
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AUE13PlayerCharacter::LookInput);

		// Fire
	/*	EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Started, this, &AUE13PlayerCharacter::OnStartFire);
		EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Completed, this, &AUE13PlayerCharacter::OnStopFire);*/

		// Zoom
		EnhancedInputComponent->BindAction(ZoomAction, ETriggerEvent::Started, this, &AUE13PlayerCharacter::Zoom, true);
		EnhancedInputComponent->BindAction(ZoomAction, ETriggerEvent::Completed, this, &AUE13PlayerCharacter::Zoom, false);

		// Reload
		//EnhancedInputComponent->BindAction(ReloadAction, ETriggerEvent::Started, this, &AUE13PlayerCharacter::Reload);
	}
	else
	{
		UE_LOG(LogUE13BaseCharacter, Error, TEXT("'%s' Failed to find an Enhanced Input Component! This template"
			"is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."),
			*GetNameSafe(this));
	}
}

void AUE13PlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

}

//
void AUE13PlayerCharacter::MoveInput(const FInputActionValue& Value)
{
	// get the Vector2D move axis
	FVector2D MovementVector = Value.Get<FVector2D>();

	if (GetController())
	{
		// pass the move inputs
		AddMovementInput(GetActorRightVector(), MovementVector.X);
		AddMovementInput(GetActorForwardVector(), MovementVector.Y);
	}

}

//
void AUE13PlayerCharacter::LookInput(const FInputActionValue& Value)
{
	// get the Vector2D look axis
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (GetController())
	{
		// pass the rotation inputs
		AddControllerYawInput(LookAxisVector.X);
		AddControllerPitchInput(LookAxisVector.Y);
	}

}


void AUE13PlayerCharacter::DoJumpStart()
{
	// pass Jump to the character
	Jump();
}

void AUE13PlayerCharacter::DoJumpEnd()
{
	// pass StopJumping to the character
	StopJumping();
}

void AUE13PlayerCharacter::OnDeath()
{
	Super::OnDeath();

	FirstPersonCameraComponent->AttachToComponent(
		GetMesh(),
		FAttachmentTransformRules::KeepWorldTransform,
		FName("head")
	);

	APlayerController* lPlayerController = Cast<APlayerController>(GetController());

	if (lPlayerController)
	{
		DisableInput(lPlayerController);
	}


}

void AUE13PlayerCharacter::Zoom(bool bIsZooming)
{
	if (bIsZooming)
	{
	
		FirstPersonCameraComponent->FieldOfView = 90.0f;
	}
	else
	{
	
		FirstPersonCameraComponent->FieldOfView = 120.0f;
	}
}
