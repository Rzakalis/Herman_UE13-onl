#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"

#include "UE13BaseCharacter.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(LogUE13BaseCharacter, Log, All);

//
UCLASS()
class HERMANDZ_API AUE13BaseCharacter : public ACharacter
{
	GENERATED_BODY()

	// METHODS

public:

	AUE13BaseCharacter();

	UFUNCTION(BlueprintCallable, BlueprintPure)
	const UUE13HealthComponent* GetHealthComponent()
	{
		return HealthComponent;
	}
	
	UFUNCTION(BlueprintCallable)
	bool GetAimPoint(FHitResult& Hit, FVector& AimPoint, float TraceDistance) const;

	float PlayReloadAnimation();

protected:

	virtual void BeginPlay() override;

	UFUNCTION()
	virtual void OnDeath();

	UFUNCTION()
	void HealthChanged(float Health, float HealthDelta);

	//PROPERTIES 

public:

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "UE13|Animation")
	UAnimationAsset* ReloadAnim;

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	class UUE13HealthComponent* HealthComponent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	class UUE13WeaponComponent* WeaponComponent;
};
