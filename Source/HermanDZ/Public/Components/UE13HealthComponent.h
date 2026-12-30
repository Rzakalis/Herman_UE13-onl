#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HermanDZ.h"
#include "UE13HealthComponent.generated.h"


DECLARE_LOG_CATEGORY_EXTERN(LogUE13HealthComponent, All, All)


//
UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class HERMANDZ_API UUE13HealthComponent : public UActorComponent
{
	GENERATED_BODY()


	/** METHODS **/

public:	

	UUE13HealthComponent();
	UFUNCTION(BlueprintCallable)
	void HealActor(float HealthToAdd);

protected:

	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, BlueprintPure)
	float GetHealth()
	{
		return Health;
	}

	UFUNCTION()
	void GetDamage(AActor* DamagedActor, float BaseDamage, const class UDamageType*
					DamageType, AController* EventInstigator,
					AActor* DamageCauser);
	
	UFUNCTION()
	void SetHealth(float NewHeath);

	UFUNCTION()
	bool IsDead() const
	{
		return FMath::IsNearlyZero( Health );
	}

	/** PROPERTIES **/
		
public:

	UPROPERTY( BlueprintReadWrite )
	float MaxHealth = 100.0f;

	FOnHealthChangedSignature OnHealthChanged;

	FOnDeathSignature OnDeath;

protected:



private:

	float Health = 0.0f;
};
