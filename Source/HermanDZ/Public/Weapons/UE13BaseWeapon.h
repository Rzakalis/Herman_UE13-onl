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
	void GetTraceData(FVector& TraceStart, FVector& TraceEnd) const;

	UFUNCTION(BlueprintImplementableEvent)
	void CreateProjectile(FVector TraceStart, FVector TraceEnd, FRotator DeltaRotator);

	void IsReloading();
	void DecreaseAmmo();

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "UE13|Ammo")
	FAmmoData GetCurrentAmmo() const { return CurrentAmmo; }

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "UE13|Ammo")
	FAmmoData GetDefaultAmmo() const { return DefaultAmmo; }

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "UE13|Ammo")
	bool IsReloadingInProgress() const { return blsRealoadInProgress; }

	void MakeHit(FHitResult& lHitResult, const FVector& lTraceStart, const FVector& lTraceEnd);



protected:

	bool HasAmmo() const;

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

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "UE13|Components")
	class UUE13BarrelComponent* BarrelComponent;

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

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "UE13|Weapon")
	TSubclassOf<UDamageType> DamageType;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "UE13|Weapon")
	FAmmoData DefaultAmmo{ 30,3 };




private:

	FAmmoData CurrentAmmo;

	bool blsRealoadInProgress = false;

};
