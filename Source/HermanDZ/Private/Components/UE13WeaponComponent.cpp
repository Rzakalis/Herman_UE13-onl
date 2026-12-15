#include "Components/UE13WeaponComponent.h"
#include "Weapons/UE13BaseWeapon.h"

UUE13WeaponComponent::UUE13WeaponComponent()
{
	PrimaryComponentTick.bCanEverTick = false;


}

void UUE13WeaponComponent::BeginPlay()
{
	Super::BeginPlay();


}

//
void UUE13WeaponComponent::StartFire()
{
	if (CurrentWeapon)
	{
		CurrentWeapon->StartFire();
	}
}

//
void UUE13WeaponComponent::StopFire()
{
	if (CurrentWeapon)
	{
		CurrentWeapon->StopFire();
	}
}

//
void UUE13WeaponComponent::Reload()
{

}

//
void UUE13WeaponComponent::NextWeapon()
{

}







