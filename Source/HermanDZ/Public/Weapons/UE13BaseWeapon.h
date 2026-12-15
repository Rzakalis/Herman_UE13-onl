#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "UE13BaseWeapon.generated.h"


UCLASS()
class HERMANDZ_API AUE13BaseWeapon : public AActor
{
	GENERATED_BODY()
	
	/* METHODS */

public:	
	AUE13BaseWeapon();

	void StartFire();

	void StopFire();

	void Reload();



protected:


private:

	virtual void BeginPlay() override;


private:



	/* PROPERTIES */

public:

	

protected:



private:


};
