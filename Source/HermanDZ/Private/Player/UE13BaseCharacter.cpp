//
#include "Player/UE13BaseCharacter.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/UE13HealthComponent.h"
#include "Components/UE13WeaponComponent.h"

DEFINE_LOG_CATEGORY(LogUE13BaseCharacter)


//
AUE13BaseCharacter::AUE13BaseCharacter()
{
 	
	PrimaryActorTick.bCanEverTick = false;

	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(55.f, 96.0f);

		// configure the character comps
	GetMesh()->SetOwnerNoSee(true);
	GetMesh()->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::WorldSpaceRepresentation;


	GetCapsuleComponent()->SetCapsuleSize(34.0f, 96.0f);

	// Configure character movement
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;
	GetCharacterMovement()->AirControl = 0.5f;

	// Health Component
	HealthComponent = CreateDefaultSubobject<UUE13HealthComponent>("HealthComponent");

	// Weapon Component
	WeaponComponent = CreateDefaultSubobject<UUE13WeaponComponent>("WeaponComponent");
}

//
void AUE13BaseCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	HealthComponent->OnDeath.AddDynamic(this, &AUE13BaseCharacter::OnDeath);
	HealthComponent->OnHealthChanged.AddDynamic(this, &AUE13BaseCharacter::HealthChanged);
}

//
void AUE13BaseCharacter::OnDeath()
{

	GetCharacterMovement()->DisableMovement();

	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	GetMesh()->DetachFromComponent(
		FDetachmentTransformRules::KeepWorldTransform);

	GetMesh()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	GetMesh()->SetAllBodiesSimulatePhysics(true);
	GetMesh()->SetAllBodiesPhysicsBlendWeight(1.0f);
	GetMesh()->WakeAllRigidBodies();

}

//
void AUE13BaseCharacter::HealthChanged(float Health, float HealthDelta)
{
	//лог перед билдом лучше УДАЛИТЬ!!! ибо много весит!!
	UE_LOG(LogUE13BaseCharacter, Warning, TEXT("BaseCharacter's health was changed from %f at %f"), Health, HealthDelta);
}
