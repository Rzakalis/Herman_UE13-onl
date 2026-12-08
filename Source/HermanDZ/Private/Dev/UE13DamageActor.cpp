#include "Dev/UE13DamageActor.h"
#include "Kismet/GameplayStatics.h"

//
AUE13DamageActor::AUE13DamageActor()
{
 	
	PrimaryActorTick.bCanEverTick = true;

}

//
void AUE13DamageActor::BeginPlay()
{
	Super::BeginPlay();
	
}

//
void AUE13DamageActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	DrawDebugSphere(GetWorld(), GetActorLocation(), DamageRadius, Segments, FColor::Red);
	if (BaseDamage < 0)
	{
		DrawDebugSphere(GetWorld(), GetActorLocation(), DamageRadius, Segments, FColor::Green);
	}
	UGameplayStatics::ApplyRadialDamage(GetWorld(), BaseDamage, GetActorLocation(),
		DamageRadius, DamageType, {},	this, nullptr, bDoFullDamage,	ECollisionChannel::ECC_Visibility);
}

