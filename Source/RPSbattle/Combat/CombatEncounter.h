#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CombatTypes.h"
#include "CombatPhase.h"
#include "CombatEncounter.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(LogCombat, Log, All);

UCLASS()
class ACombatEncounter : public AActor 
{
    GENERATED_BODY()

    public:
    ACombatEncounter();

    virtual void BeginPlay() override;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
    TObjectPtr<AActor> TestEnemy;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
    TObjectPtr<AActor> TestHero;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
    bool IsHeroTurn = true;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
    ECombatPhase Phase = ECombatPhase::TurnIdle;

    UFUNCTION(BlueprintCallable,Category = "Combat")
    void ChooseGesture(ERPSGesture Gesture);
    };