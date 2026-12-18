#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"

#include "UE13WeaponComponent.generated.h"

class AUE13BaseWeapon;
class AUE13BaseCharacter;

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))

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

	UFUNCTION(BlueprintCallable)
	void NextWeapon();

	UFUNCTION()
	void EquipWeapon(int32 WeaponIndex);


protected:

	virtual void BeginPlay() override;

	UFUNCTION()
	void AttachWeaponToSocket(AUE13BaseWeapon* WeaponToEquip, bool bToEquip);

private:

	UFUNCTION()
	void SpawnWeapon();


	/* PROPERTIES */

public:

	UPROPERTY(BlueprintReadOnly)
	AUE13BaseWeapon* CurrentWeapon = nullptr;

protected:

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "UE13")
	TArray<TSubclassOf<AUE13BaseWeapon>> WeaponClasses;

	UPROPERTY(BlueprintReadOnly)
	TArray<AUE13BaseWeapon*> Weapons;

	UPROPERTY(VisibleAnywhere)
	int32 CurrentWeaponIndex = 0;

	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	AActor* Owner;

	UPROPERTY(EditDefaultsOnly)
	FName WeaponSocketName;

private: 
		


};
