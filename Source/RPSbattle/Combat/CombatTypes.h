#pragma once

#include "CoreMinimal.h"
#include "CombatTypes.generated.h"

UENUM(BlueprintType)
enum class EOutcomeResult : uint8
{
    Win,
    Draw,
    Lose
};

UENUM(BlueprintType)
enum class EActionCategory : uint8
{
    Attack,
    Fient,
    Clash
};

UENUM(BlueprintType)
enum class EEffectType : uint8
{
    Damage,
    Heal,
    ApplyStatus,
    RemoveStatus
};

UENUM(BlueprintType)
enum class EEffectTarget : uint8
{
    Self,
    Opponent,
    Both
};

USTRUCT(BlueprintType)
struct FEffectSpec
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere,BlueprintReadOnly)
    EEffectType Type = EEffectType::Damage;

    UPROPERTY(EditAnywhere,BlueprintReadOnly)
    EEffectTarget Target = EEffectTarget::Opponent;

    UPROPERTY(EditAnywhere,BlueprintReadOnly)
    float Magnitude = 0.0f;

    UPROPERTY(EditAnywhere,BlueprintReadOnly)
    float Duration = 0.0f;
};

USTRUCT(BlueprintType)
struct FActionOutcome
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere,BlueprintReadOnly)
    TArray<FEffectSpec> Effects;
};



UENUM(BlueprintType) 
enum class ERPSGesture : uint8
{
    Strike,
    Guard,
    Feint
};

UENUM(BlueprintType)
enum class ERPSOutcome : uint8
{
    Hit,
    Clash,
    Counter
};

USTRUCT(BlueprintType)
struct FRPSResolveResult
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly)
    ERPSOutcome Outcome = ERPSOutcome::Clash;

    UPROPERTY(BlueprintReadOnly)
    float DamageMultiplier = 0.5f;
    
};