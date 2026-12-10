#pragma once

#include "CoreMinimal.h"
#include "Player/UE13BaseCharacter.h"
#include "InputActionValue.h"
#include "InputAction.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/SpringArmComponent.h"

#include "UE13PlayerCharacter.generated.h"

/**
 * 
 */
UCLASS()
class HERMANDZ_API AUE13PlayerCharacter : public AUE13BaseCharacter
{
	GENERATED_BODY()
	
	// METHODS


public:

	AUE13PlayerCharacter();

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

protected:

	virtual void BeginPlay() override;

	void MoveInput(const FInputActionValue& Value);

	void LookInput(const FInputActionValue& Value);

	void OnDeath() override;

	void Zoom(bool blsIsZooming);

	//PROPERTIES

private:

	/** Pawn mesh: first person view (arms; seen only by self) */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UE13|Components", meta = (AllowPrivateAccess = "true"))
	USkeletalMeshComponent* FirstPersonMesh;

	/** First person camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UE13|Components", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FirstPersonCameraComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UE13|Components", meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* SpringArmComponent;

protected:

	/** Jump Input Action */
	UPROPERTY(EditAnywhere, Category = "UE13|Input")
	UInputAction* JumpAction;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, Category = "UE13|Input")
	UInputAction* MoveAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, Category = "UE13|Input")
	class UInputAction* LookAction;

	/** Mouse Look Input Action */
	UPROPERTY(EditAnywhere, Category = "UE13|Input")
	class UInputAction* MouseLookAction;
	/** Handles jump start inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category = "UE13|Input")
	virtual void DoJumpStart();

	/** Handles jump end inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category = "UE13|Input")
	virtual void DoJumpEnd();

	/** Fire Input Action */
	UPROPERTY(EditAnywhere, Category = "UE13|Input")
	class UInputAction* FireAction;

	/** Zoom Input Action */
	UPROPERTY(EditAnywhere, Category = "UE13|Input")
	class UInputAction* ZoomAction;

	/** Reload Input Action */
	UPROPERTY(EditAnywhere, Category = "UE13|Input")
	class UInputAction* ReloadAction;
};
