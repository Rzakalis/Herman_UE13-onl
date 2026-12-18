#include "Weapons/UE13BaseWeapon.h"
#include "Player/UE13BaseCharacter.h"
#include "Kismet/KismetSystemLibrary.h"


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

}

//
void AUE13BaseWeapon::StartFire()
{
	GetWorldTimerManager().SetTimer(ShotTimerHandle, this, &AUE13BaseWeapon::MakeShot,TimeBetweenShots, true, 0.0f);
}

//
void AUE13BaseWeapon::StopFire()
{
	GetWorldTimerManager().ClearTimer(ShotTimerHandle);
}

//
void AUE13BaseWeapon::Reload()
{
	GetWorldTimerManager().SetTimer(ReloadTimerHandle, this, &AUE13BaseWeapon::IsReload, 1.0f, false, -1.0f);
}

void AUE13BaseWeapon::MakeShot()
{
	FVector lTraceStart, lTraceEnd;

	// Get Charater
	const auto lBaseCharacter = Cast<AUE13BaseCharacter>(GetOwner());
	if (!lBaseCharacter)
	{
		return;
	}

	FHitResult lHit;
	FVector lAimPoint;


	if (!lBaseCharacter->GetAimPoint( lHit, lAimPoint, TraceDistance))
	{
		return;
	}

	lTraceStart = WeaponMesh->GetSocketLocation(MuzzleSocketName);

	FVector lShotDirection = (lAimPoint - lTraceStart).GetSafeNormal();

	if (lShotDirection.IsNearlyZero())
	{
		lShotDirection = lBaseCharacter->GetBaseAimRotation().Vector();
	}

	lTraceEnd = lTraceStart + lShotDirection * TraceDistance;

	UKismetSystemLibrary::DrawDebugLine(GetWorld(), lTraceStart, lTraceEnd, FLinearColor::Red, 1.0f, 1.0f);
}

void AUE13BaseWeapon::IsReload()
{
	UE_LOG(LogUE13BaseWeapon, Warning, TEXT("Reloading"));
}




