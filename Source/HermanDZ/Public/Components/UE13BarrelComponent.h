#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "UE13BarrelComponent.generated.h"


//
UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class HERMANDZ_API UUE13BarrelComponent : public USceneComponent
{
	GENERATED_BODY()

public:	

	UUE13BarrelComponent();

	UFUNCTION(BlueprintCallable, Category = "UE13|Barrel")
	AActor* SpawnProjectile();

protected:

	virtual void BeginPlay() override;

	FVector GetMuzzleLocation() const;
	void GetAimView(FVector& OutViewLocation, FVector& OutViewDirection) const;
	FVector ComputeAimPoint(const FVector& ViewLocation, const FVector& ViewDirection) const;

public:	

		UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "UE13|Barrel")
	TSubclassOf<AActor> ProjectileClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "UE13|Barrel")
	FName MuzzleSocketName = FName("Muzzle");

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "UE13|Barrel")
	float TraceDistance = 15000.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "UE13|Barrel")
	bool bDrawDebug = false;
		
};
