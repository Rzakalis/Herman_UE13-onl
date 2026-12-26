#include "Weapons/UE13BaseWeapon.h"
#include "Player/UE13BaseCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "Components/UE13BarrelComponent.h"

DEFINE_LOG_CATEGORY_STATIC(LogUE13BaseWeapon, All, All);

//
AUE13BaseWeapon::AUE13BaseWeapon()
{
 	
	PrimaryActorTick.bCanEverTick = false;

	WeaponMesh = CreateDefaultSubobject<USkeletalMeshComponent>("WeaponMesh");
	SetRootComponent(WeaponMesh);

	BarrelComponent = CreateDefaultSubobject<UUE13BarrelComponent>("BarrelComponent");
	BarrelComponent->SetupAttachment(WeaponMesh, MuzzleSocketName);
}

//
void AUE13BaseWeapon::BeginPlay()
{
	Super::BeginPlay();
	check(WeaponMesh);

	CurrentAmmo = DefaultAmmo;


}

//
void AUE13BaseWeapon::StartFire()
{
	if (blsRealoadInProgress || !HasAmmo())
	{
		return;
	}

	GetWorldTimerManager().SetTimer(ShotTimerHandle, this, &AUE13BaseWeapon::MakeShot, TimeBetweenShots, true, 0.0f);
}

//
void AUE13BaseWeapon::StopFire()
{
	GetWorldTimerManager().ClearTimer(ShotTimerHandle);
}

//
void AUE13BaseWeapon::Reload()
{
	if (blsRealoadInProgress || CurrentAmmo.Clips <= 0 || CurrentAmmo.Bullets == DefaultAmmo.Bullets)
	{
		return;
	}

	const auto lBaseCharacter = Cast<AUE13BaseCharacter>(GetOwner());
	if (!lBaseCharacter)
	{
		return;
	}

	StopFire();

	const float lReloadAnimTime = FMath::Max(0.1f, lBaseCharacter->PlayReloadAnimation());
	blsRealoadInProgress = true;

	CurrentAmmo.Clips--;
	CurrentAmmo.Bullets = DefaultAmmo.Bullets;

	GetWorldTimerManager().SetTimer(ReloadTimerHandle, this, &AUE13BaseWeapon::IsReloading, lReloadAnimTime, false);
}

//
bool AUE13BaseWeapon::HasAmmo() const
{
	return CurrentAmmo.Bullets > 0 || CurrentAmmo.Clips > 0;
}

//
void AUE13BaseWeapon::MakeShot()
{
	if (blsRealoadInProgress || CurrentAmmo.Bullets <= 0)
	{
		StopFire();
		return;
	}

	if (BarrelComponent)
	{
		BarrelComponent->SpawnProjectile();
	}

	DecreaseAmmo();
}

//
void AUE13BaseWeapon::DecreaseAmmo()
{
	CurrentAmmo.Bullets = FMath::Max(0, CurrentAmmo.Bullets - 1);

	if (CurrentAmmo.Bullets == 0)
	{
		StopFire();

		if (CurrentAmmo.Clips > 0)
		{
			Reload();
		}
	}
}
//
void AUE13BaseWeapon::GetTraceData(FVector& TraceStart, FVector& TraceEnd) const
{

	// Get Charater
	const auto lBaseCharacter = Cast<AUE13BaseCharacter>(GetOwner());
	if (!lBaseCharacter)
	{
		return;
	}

	FHitResult lHit;
	FVector lAimPoint;

	// Get Player View Rotation
	if (!lBaseCharacter->GetAimPoint(lHit, lAimPoint, TraceDistance))
	{
		return;
	}

	TraceStart = WeaponMesh->GetSocketLocation(MuzzleSocketName);

	FVector lShotDirection = (lAimPoint - TraceStart).GetSafeNormal();

	if (lShotDirection.IsNearlyZero())
	{
		lShotDirection = lBaseCharacter->GetBaseAimRotation().Vector();
	}

	TraceEnd = TraceStart + lShotDirection * TraceDistance;
}

//
void AUE13BaseWeapon::IsReloading()
{
	blsRealoadInProgress = !blsRealoadInProgress;
}



//
void AUE13BaseWeapon::MakeHit(FHitResult& HitResult, const FVector& TraceStart, const FVector& TraceEnd)
{
	if (!GetWorld())
	{
		return;
	}
	
	FCollisionQueryParams lParams;
	lParams.AddIgnoredActor(GetOwner());

	GetWorld()->LineTraceSingleByChannel(HitResult, TraceStart, TraceEnd, ECollisionChannel::ECC_Visibility, lParams);

	
	UGameplayStatics::ApplyDamage(HitResult.GetActor(), 10.0F, nullptr, this, DamageType);
}




