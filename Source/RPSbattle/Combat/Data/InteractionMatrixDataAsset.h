#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Combat/CombatTypes.h"
#include "Data/ActionDataAsset.h"
#include "InteractionMatrixDataAsset.generated.h"


UCLASS()
class RPSBATTLE_API UInteractionMatrixDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

	public:

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Interactions")
	TArray<FInteractionEntry> Interactions;

	
};
