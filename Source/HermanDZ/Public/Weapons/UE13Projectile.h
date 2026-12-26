#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "UE13Projectile.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UProjectileMovementComponent;
class UDamageType;

//
UCLASS()
class HERMANDZ_API AUE13Projectile : public AActor
{
	GENERATED_BODY()

public:
	AUE13Projectile();

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	void OnProjectileHit(UPrimitiveComponent* HitComponent,	AActor* OtherActor,	UPrimitiveComponent* OtherComp,	FVector NormalImpulse, const FHitResult& Hit);

protected:

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UE13|Components")
	USphereComponent* CollisionComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UE13|Components")
	UStaticMeshComponent* MeshComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UE13|Components")
	UProjectileMovementComponent* ProjectileMovement;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "UE13|Projectile")
	float Damage = 25.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "UE13|Projectile")
	TSubclassOf<UDamageType> DamageType;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "UE13|Projectile")
	float LifeSeconds = 5.0f;
};
