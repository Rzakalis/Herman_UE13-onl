#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"

#include "UE13WeaponComponent.generated.h"

class AUE13BaseWeapon;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class HERMANDZ_API UUE13WeaponComponent : public UActorComponent
{
	GENERATED_BODY()

	/* METHODS */

public:	
	UUE13WeaponComponent();

	UFUNCTION()
	void StartFire();

	UFUNCTION()
	void StopFire();

	UFUNCTION()
	void Reload();

	UFUNCTION()
	void NextWeapon();



protected:

	virtual void BeginPlay() override;

private:



	/* PROPERTIES */

public:

	UPROPERTY(BlueprintReadOnly)
	AUE13BaseWeapon* CurrentWeapon = nullptr;

protected:

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "UE13")
	TArray<TSubclassOf<AUE13BaseWeapon>> WeaponClasses;

private: 
		
};
