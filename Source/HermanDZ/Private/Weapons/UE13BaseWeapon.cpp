#include "Weapons/UE13BaseWeapon.h"
#include "Player/UE13BaseCharacter.h"
#include "Kismet/GameplayStatics.h"

DEFINE_LOG_CATEGORY_STATIC(LogUE13BaseWeapon, All, All);

//
AUE13BaseWeapon::AUE13BaseWeapon()
{
 	
	PrimaryActorTick.bCanEverTick = false;

	WeaponMesh = CreateDefaultSubobject<USkeletalMeshComponent>("WeaponMesh");
	SetRootComponent(WeaponMesh);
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
	if (!blsRealoadInProgress)
	{
		GetWorldTimerManager().SetTimer(ShotTimerHandle, this, &AUE13BaseWeapon::MakeShot, TimeBetweenShots, true, 0.0f);
	}
}

//
void AUE13BaseWeapon::StopFire()
{
	GetWorldTimerManager().ClearTimer(ShotTimerHandle);
}

//
void AUE13BaseWeapon::Reload()
{
	if (CurrentAmmo.Clips == 0)
	{
		return;
	}

	if (CurrentAmmo.Bullets == DefaultAmmo.Bullets)
	{
		return;
	}

	// Get Charater
	const auto lBaseCharacter = Cast<AUE13BaseCharacter>(GetOwner());
	if (!lBaseCharacter)
	{
		return;
	}

	float lReloadAnimTime = lBaseCharacter->PlayReloadAnimation();
	blsRealoadInProgress = true;

	GetWorldTimerManager().SetTimer(ReloadTimerHandle, this, &AUE13BaseWeapon::IsReloading, 1.0f, false, lReloadAnimTime);

	CurrentAmmo.Clips--;
	CurrentAmmo.Bullets = DefaultAmmo.Bullets;
}

void AUE13BaseWeapon::MakeShot()
{
	FVector lTraceStart, lTraceEnd;

	// Shooting from TraceData
	GetTraceData(lTraceStart, lTraceEnd);
	FHitResult lHitResult;
	MakeHit(lHitResult, lTraceStart, lTraceEnd);

	/////////////////////////////////////////
	// Shooting from Create Actor Projectile
	//FRotator lDeltaRotator;
	//CreateProjectile(lTraceStart, lTraceEnd, lDeltaRotator);
	/////////////////////////////////////////
	
	DecreaseAmmo();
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

void AUE13BaseWeapon::DecreaseAmmo()
{
	CurrentAmmo.Bullets--;

	if (CurrentAmmo.Bullets == 0)
	{
		StopFire();
		Reload();
	}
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




