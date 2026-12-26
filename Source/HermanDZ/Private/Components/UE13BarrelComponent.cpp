#include "Components/UE13BarrelComponent.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "DrawDebugHelpers.h"

//
void UUE13BarrelComponent::BeginPlay()
{
	Super::BeginPlay();

}

//
UUE13BarrelComponent::UUE13BarrelComponent()
{
	PrimaryComponentTick.bCanEverTick = false;


}

//
FVector UUE13BarrelComponent::GetMuzzleLocation() const
{
	if (MuzzleSocketName != NAME_None)
	{
		if (USceneComponent* ParentComp = GetAttachParent())
		{
			if (ParentComp->DoesSocketExist(MuzzleSocketName))
			{
				return ParentComp->GetSocketLocation(MuzzleSocketName);
			}
		}
	}

	return GetComponentLocation();
}

//
void UUE13BarrelComponent::GetAimView(FVector& OutViewLocation, FVector& OutViewDirection) const
{
	AActor* OwnerActor = GetOwner();
	APawn* OwnerPawn = Cast<APawn>(OwnerActor);
	if (!OwnerPawn && OwnerActor)
	{
		OwnerPawn = Cast<APawn>(OwnerActor->GetOwner());
	}

	if (OwnerPawn)
	{
		if (APlayerController* PC = Cast<APlayerController>(OwnerPawn->GetController()))
		{
			FRotator ViewRot;
			PC->GetPlayerViewPoint(OutViewLocation, ViewRot);
			OutViewDirection = ViewRot.Vector();
			return;
		}

		// Бот (AIController / нет камеры): берём направление прицеливания павна, а при нуле — ствол
		OutViewLocation = GetMuzzleLocation();
		const FVector AimDir = OwnerPawn->GetBaseAimRotation().Vector();
		OutViewDirection = AimDir.IsNearlyZero() ? GetForwardVector() : AimDir.GetSafeNormal();
		return;
	}

	// Любой другой Actor (например, турель)
	OutViewLocation = GetMuzzleLocation();
	OutViewDirection = GetForwardVector();
}

FVector UUE13BarrelComponent::ComputeAimPoint(const FVector& ViewLocation, const FVector& ViewDirection) const
{
	const FVector TraceEnd = ViewLocation + ViewDirection * TraceDistance;

	UWorld* World = GetWorld();
	if (!World)
	{
		return TraceEnd;
	}

	FHitResult Hit;
	FCollisionQueryParams Params;
	Params.bTraceComplex = false;

	if (AActor* OwnerActor = GetOwner())
	{
		Params.AddIgnoredActor(OwnerActor);
		if (AActor* TopOwner = OwnerActor->GetOwner())
		{
			Params.AddIgnoredActor(TopOwner);
		}
	}

	if (World->LineTraceSingleByChannel(Hit, ViewLocation, TraceEnd, ECC_Visibility, Params))
	{
		return Hit.ImpactPoint;
	}

	return TraceEnd;
}

AActor* UUE13BarrelComponent::SpawnProjectile()
{
	UWorld* World = GetWorld();
	if (!World || !ProjectileClass)
	{
		return nullptr;
	}

	const FVector MuzzleLocation = GetMuzzleLocation();

	FVector ViewLocation;
	FVector ViewDirection;
	GetAimView(ViewLocation, ViewDirection);

	const FVector AimPoint = ComputeAimPoint(ViewLocation, ViewDirection);

	FVector ShotDirection = (AimPoint - MuzzleLocation).GetSafeNormal();
	if (ShotDirection.IsNearlyZero())
	{
		ShotDirection = ViewDirection.GetSafeNormal();
	}

	const FRotator SpawnRotation = ShotDirection.Rotation();

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = GetOwner();
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	if (AActor* OwnerActor = GetOwner())
	{
		SpawnParams.Instigator = Cast<APawn>(OwnerActor) ? Cast<APawn>(OwnerActor) : OwnerActor->GetInstigator();
	}

	if (bDrawDebug)
	{
		DrawDebugLine(World, ViewLocation, AimPoint, FColor::Green, false, 1.5f, 0, 1.0f);
		DrawDebugLine(World, MuzzleLocation, AimPoint, FColor::Red, false, 1.5f, 0, 1.5f);
	}

	return World->SpawnActor<AActor>(ProjectileClass, MuzzleLocation, SpawnRotation, SpawnParams);
}

