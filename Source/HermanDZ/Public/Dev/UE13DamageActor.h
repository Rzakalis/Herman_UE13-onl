#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "UE13DamageActor.generated.h"

//
UCLASS()
class HERMANDZ_API AUE13DamageActor : public AActor
{
	GENERATED_BODY()
	
public:	

	AUE13DamageActor();

	virtual void Tick(float DeltaTime) override;


protected:

	virtual void BeginPlay() override;

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int32 Segments = 12;

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float BaseDamage = 10.0f;

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float DamageRadius = 500.0f;

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TSubclassOf <class UDamageType> DamageType;

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	bool bDoFullDamage = false;

};
