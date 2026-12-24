#pragma once

#include "CoreMinimal.h"

#include "HermanDZ.generated.h"

/** Main log category used across the project */
DECLARE_LOG_CATEGORY_EXTERN(LogHermanDZ, Log, All);

/** Health Delegates **/
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDeathSignature);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnHealthChangedSignature, float, Health, float, HeathDelta);


UENUM(BlueprintType)
enum class EWeaponType : uint8
{
	None,
	Pistol,
	Rifle,
	GrenadeLauncher,
	Knife,
};

USTRUCT(BlueprintType)
struct FAmmoData
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "UE13|Weapon")
	int32 Bullets;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "UE13|Weapon")
	int32 Clips;
};