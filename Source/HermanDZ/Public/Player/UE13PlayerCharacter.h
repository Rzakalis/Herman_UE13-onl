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

	/* weapons */

	void OnStartFire();

	void OnStopFire();

	void Reload();


	//PROPERTIES

public: 

	UFUNCTION(BlueprintCallable, Category = "UE13|Movement")
	void Prone();

	UFUNCTION(BlueprintCallable, Category = "UE13|Movement")
	void StopProne();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UE13|Movement")
	bool bIsProne = false;


private:

	/** Pawn mesh: first person view (arms; seen only by self) */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UE13|Components", meta = (AllowPrivateAccess = "true"))
	USkeletalMeshComponent* FirstPersonMesh;

	/** First person camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UE13|Components", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FirstPersonCameraComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UE13|Components", meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* SpringArmComponent;

	UPROPERTY(EditAnywhere, Category = "UE13|Movement")
	float StandingCameraHeight = 64.0f;

	UPROPERTY(EditAnywhere, Category = "UE13|Movement")
	float ProneCameraHeight = 0.0f;

	UPROPERTY(EditAnywhere, Category = "UE13|Movement")
	float CrouchCameraHeight = 50.0f;

	float TargetCameraHeight = 64.0f;

	UPROPERTY(EditAnywhere, Category = "UE13|Movement")
	float CameraInterpSpeed = 5.0f;

	UPROPERTY(EditAnywhere, Category = "UE13|Input")
	UInputAction* CameraSwitchAction;

	bool bIsThirdPerson = false;

	void ToggleCameraView();
	void ApplyCameraView();

protected:

	virtual void Tick(float DeltaTime) override;

	/** Jump Input Action */
	UPROPERTY(EditAnywhere, Category = "UE13|Input")
	UInputAction* JumpAction;

	UPROPERTY(EditAnywhere, Category = "UE13|Input")
	UInputAction* ProneAction;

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

	UFUNCTION(BlueprintPure, Category = "UE13|Movement")
	bool IsCharacterCrouching() const;

	/** Zoom Input Action */
	UPROPERTY(EditAnywhere, Category = "UE13|Input")
	class UInputAction* ZoomAction;

	/** Fire Input Action */
	UPROPERTY(EditAnywhere, Category = "UE13|Input")
	class UInputAction* FireAction;

	/** Reload Input Action */
	UPROPERTY(EditAnywhere, Category = "UE13|Input")
	class UInputAction* ReloadAction;

	UPROPERTY(EditAnywhere, Category = "UE13|Input")
	class UInputAction* CrouchAction;
	void CrouchInput();
};
