#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HermanDZ.h"

#include "UE13BaseWeapon.generated.h"


UCLASS()
class HERMANDZ_API AUE13BaseWeapon : public AActor
{
	GENERATED_BODY()
	
	/* METHODS */

public:	
	AUE13BaseWeapon();

	//From Input
	void StartFire();
	void StopFire();
	void Reload();


	void MakeShot();
	void IsReload();



protected:


private:

	virtual void BeginPlay() override;


private:



	/* PROPERTIES */

public:

	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	EWeaponType WeaponType;

protected:

	UPROPERTY( VisibleAnywhere, BlueprintReadWrite, Category = "UE13|Components")
	USkeletalMeshComponent* WeaponMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FTimerHandle ShotTimerHandle;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FTimerHandle ReloadTimerHandle;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "UE13|Weapon")
	float TimeBetweenShots = 0.3f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "UE13|Weapon")
	float TraceDistance = 1500.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "UE13|Weapon")
	FName MuzzleSocketName = "Muzzle";

private:


};
