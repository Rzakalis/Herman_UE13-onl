#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"

#include "UE13BaseCharacter.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(LogUE13BaseCharacter, Log, All);

//
UCLASS()
class HERMANDZ_API AUE13BaseCharacter : public ACharacter
{
	GENERATED_BODY()

	// METHODS

public:

	AUE13BaseCharacter();


protected:

	virtual void BeginPlay() override;

	//PROPERTIES 




};
