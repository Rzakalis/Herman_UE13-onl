#include "Components/UE13WeaponComponent.h"
#include "Weapons/UE13BaseWeapon.h"
#include "Player/UE13BaseCharacter.h"
#include "HermanDZ.h"

DEFINE_LOG_CATEGORY_STATIC(LogUE13WeaponComponent, Log, All);


//
UUE13WeaponComponent::UUE13WeaponComponent()
{
	PrimaryComponentTick.bCanEverTick = false;


}

//
void UUE13WeaponComponent::BeginPlay()
{
	Super::BeginPlay();

	Owner = Cast<AActor>(GetOwner());
	if (!Owner)
	{
		UE_LOG(LogUE13WeaponComponent, Warning, TEXT("UE13WeaponComponent -> BeginPlay -> No Valid Owner"));
		return;
	}

	Weapons.Empty();
	CurrentWeapon = nullptr;

	SpawnWeapon();

	if (Weapons.IsEmpty())
	{
		return;
	}

	EquipWeapon(CurrentWeaponIndex);
}


//
void UUE13WeaponComponent::AttachWeaponToSocket(AUE13BaseWeapon* WeaponToEquip, bool bToEquip)
{
	if (!WeaponToEquip)
	{
		return;
	}

	auto lCharacter = Cast<AUE13BaseCharacter>(Owner);
	if (!lCharacter)
	{
		return;
	}

	auto lCharacterMesh = lCharacter->GetMesh();
	if (!lCharacterMesh)
	{
		return;
	}

	FAttachmentTransformRules lAttachmentRules(
		EAttachmentRule::SnapToTarget, // Location
		EAttachmentRule::SnapToTarget, // Rotation
		EAttachmentRule::KeepRelative, // Scale (не ломаем размер оружия!)
		true
	);

	// Оружие в руках
	if (bToEquip)
	{
		WeaponToEquip->AttachToComponent(lCharacterMesh, lAttachmentRules, "WeaponEquipSocket");
	}
	// Оружие на поясе
	else
	{
		switch (WeaponToEquip->WeaponType)
		{
		case EWeaponType::Pistol:
			WeaponSocketName = "PistolArmorySocket";
			break;

		case EWeaponType::Rifle:
			WeaponSocketName = "RifleArmorySocket";
			break;

		case EWeaponType::GrenadeLauncher:
			WeaponSocketName = "GrenadeArmorySocket";
			break;

		case EWeaponType::Knife:
			WeaponSocketName = "KnifeArmorySocket";
			break;

		default:
			UE_LOG(LogUE13WeaponComponent, Warning,
				TEXT("WeaponType is not correct!"));
			return;
		}

		WeaponToEquip->AttachToComponent(lCharacterMesh, lAttachmentRules, WeaponSocketName);
	}
		

}
	


//
void UUE13WeaponComponent::SpawnWeapon()
{
	if (!GetWorld())
	{
		return;
	}
	
	for (auto lWeaponClass : WeaponClasses)
	{
		if (!lWeaponClass)
		{
			continue;
		}

		AUE13BaseWeapon* lSpawnedWeapon = GetWorld()->SpawnActor<AUE13BaseWeapon>(lWeaponClass);

		if (!lSpawnedWeapon)
		{
			continue;
		}

		lSpawnedWeapon->SetOwner( Owner);
		AttachWeaponToSocket(lSpawnedWeapon, false);
		Weapons.Add(lSpawnedWeapon);
	}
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
	if (CurrentWeapon)
	{
		CurrentWeapon->Reload();
	}
}

//
void UUE13WeaponComponent::NextWeapon()
{
	if (Weapons.IsEmpty())
	{
		return;
	}

	CurrentWeaponIndex = (CurrentWeaponIndex + 1) % Weapons.Num();
	EquipWeapon(CurrentWeaponIndex);
}

//
void UUE13WeaponComponent::EquipWeapon(int32 WeaponIndex)
{
	if (Weapons.IsEmpty() || !Weapons.IsValidIndex(WeaponIndex))
	{
		return;
	}

	AUE13BaseWeapon* lNewWeapon = Weapons[WeaponIndex];
	if (!IsValid(lNewWeapon))
		return;

	if (IsValid(CurrentWeapon) && CurrentWeapon != lNewWeapon)
	{
		CurrentWeapon->StopFire();
		AttachWeaponToSocket(CurrentWeapon, false);
	}

	CurrentWeapon = lNewWeapon;
	AttachWeaponToSocket(CurrentWeapon, true);

	CurrentWeaponIndex = WeaponIndex;
}







