#include "CombatEncounter.h"
#include "CombatComponent.h"
#include "RPSResolver.h"
#include "GameFramework/PlayerController.h"

DEFINE_LOG_CATEGORY(LogCombat); 

ACombatEncounter::ACombatEncounter()
{
}

void ACombatEncounter::BeginPlay()
{
	Super::BeginPlay();

	if (TestHero == nullptr)
	{
		APlayerController* PC = GetWorld()->GetFirstPlayerController();
		if (PC)
		{
			TestHero = PC->GetPawn();
		}
	}
}

void ACombatEncounter::ChooseGesture(ERPSGesture Gesture)
{
	if (Phase != ECombatPhase::TurnIdle)
	{
		switch (Phase)
		{
		case ECombatPhase::Ended:
			UE_LOG(LogCombat, Error, TEXT("ChooseGesture(%s) rejected: combat already ended (heroTurn=%s)"), *StaticEnum<ERPSGesture>()->GetNameStringByValue(static_cast<int64>(Phase)), IsHeroTurn ? TEXT("Hero") : TEXT("Enemy"));
			return;

		case ECombatPhase::OutOfCombat:
			UE_LOG(LogCombat, Warning, TEXT("ChooseGesture(%s) rejected: not in combat"), *StaticEnum<ERPSGesture>()->GetNameStringByValue(static_cast<int64>(Phase)));
			return;

		default:
			UE_LOG(LogCombat, Error, TEXT("ChooseGesture rejected: unknown phase %d"), static_cast<int32>(Phase));
			return;
		}
	}
	if (TestHero == nullptr)
	{
		APlayerController* PC = GetWorld()->GetFirstPlayerController();
		if (PC)
		{
			TestHero = PC->GetPawn();
		}
	}

	if (TestHero == nullptr || TestEnemy == nullptr)
	{
		return;
	}

	ERPSGesture EnemyGesture = ERPSGesture::Guard;
	FRPSResolveResult Result;
	AActor* Attacker = nullptr;
	AActor* Defender = nullptr;
	if (IsHeroTurn)
	{
		Attacker = TestHero;
		Defender = TestEnemy;
		Result = URPSResolver::Resolve(Gesture, EnemyGesture);
	}
	else
	{
		Attacker = TestEnemy;
		Defender = TestHero;
		Result = URPSResolver::Resolve(EnemyGesture, Gesture);
	}

	UCombatComponent* AttackerCombat = Attacker->FindComponentByClass<UCombatComponent>();
	UCombatComponent* DefenderCombat = Defender->FindComponentByClass<UCombatComponent>();
	if (!AttackerCombat)
	{
		UE_LOG(LogCombat, Error, TEXT("%s  Attacker lacks CombatComponent"), *GetNameSafe(Attacker));
		return;
	}
	if (!DefenderCombat)
	{
		UE_LOG(LogCombat, Error, TEXT("%s Defender lacks CombatComponent"), *GetNameSafe(Defender));
		return;
	}
		
	const bool bDefenderTakeDamage = (Result.Outcome == ERPSOutcome::Hit || Result.Outcome == ERPSOutcome::Clash);
	UCombatComponent* Victim = bDefenderTakeDamage ? DefenderCombat : AttackerCombat;
	UCombatComponent* Aggressor = bDefenderTakeDamage ? AttackerCombat : DefenderCombat;
	const float Damage = Aggressor->BaseDamage * Result.DamageMultiplier;
	
	Victim->ApplyDamage(Damage);
	UE_LOG(LogCombat, Log, TEXT("%s deals %.1f damage to %s , result %s , victim current hp:%.1f turn=%s"), *GetNameSafe(Attacker), Damage, *GetNameSafe(Victim->GetOwner()), *StaticEnum<ERPSOutcome>()->GetNameStringByValue(static_cast<int64>(Result.Outcome)), Victim->CurrentHP, IsHeroTurn ? TEXT("Hero") : TEXT("Enemy"));
	
	if (AttackerCombat->IsDead() || DefenderCombat->IsDead()) { Phase = ECombatPhase::Ended; }
	else { IsHeroTurn = !IsHeroTurn; }
	
}
