#include "Components/UE13HealthComponent.h"


DEFINE_LOG_CATEGORY(LogUE13HealthComponent)


// 
UUE13HealthComponent::UUE13HealthComponent()
{
	PrimaryComponentTick.bCanEverTick = false;


}


// 
void UUE13HealthComponent::BeginPlay()
{
	Super::BeginPlay();

	AActor* Owner = GetOwner();
	
	if (Owner)
	{
		Owner->OnTakeAnyDamage.AddDynamic(this, &UUE13HealthComponent::GetDamage);
		SetHealth(MaxHealth);


		//лог перед билдом лучше УДАЛИТЬ!!! ибо много весит!!
		UE_LOG(LogUE13HealthComponent, Warning, TEXT("Health Component was succssesful initialised"));

	}
}

//
void UUE13HealthComponent::GetDamage(AActor* DamagedActor, float BaseDamage, const class UDamageType*
									DamageType, AController* EventInstigator,
									AActor* DamageCauser)
{
	if (BaseDamage <= 0.0f || IsDead())
	{
		return;
	}

	float lNewHealth = Health - BaseDamage;
	SetHealth(lNewHealth);

	if (IsDead())
	{
		OnDeath.Broadcast();

	}
}


//
void UUE13HealthComponent::SetHealth(float NewHealth)
{
	float lUpdatedHeath = FMath::Clamp(NewHealth, 0.0f, MaxHealth);
	float lHealthDelta = lUpdatedHeath - Health;

	Health = lUpdatedHeath;

	OnHealthChanged.Broadcast(Health, lHealthDelta);

	//лог перед билдом лучше УДАЛИТЬ!!! ибо много весит!!
	UE_LOG(LogUE13HealthComponent, Warning, TEXT("Health Component -> SetHealth()"));
}


//
void UUE13HealthComponent::HealActor(float HealthToAdd)
{
	float lUpdatedHeath = FMath::Clamp(HealthToAdd, 0.0f, MaxHealth);
	float lHealthDelta = lUpdatedHeath + Health;
	lHealthDelta = FMath::Clamp(lHealthDelta, HealthToAdd, MaxHealth);

	Health = lHealthDelta;

	OnHealthChanged.Broadcast(Health, lHealthDelta);
}
