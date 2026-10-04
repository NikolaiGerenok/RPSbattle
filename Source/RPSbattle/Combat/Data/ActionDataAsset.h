	#pragma once
	#include "CoreMinimal.h"
	#include "Engine/DataAsset.h"
	#include "Combat/CombatTypes.h"
	#include "ActionDataAsset.generated.h"

	UCLASS()
	class RPSBATTLE_API UActionDataAsset : public UPrimaryDataAsset
	{
		GENERATED_BODY()

		public:

		UPROPERTY(EditAnyWhere, BlueprintReadOnly, Category = "Action")
		FName ActionID;

		UPROPERTY(EditAnyWhere, BlueprintReadOnly, Category = "Action")
		FText DisplayName;

		UPROPERTY(EditAnyWhere, BlueprintReadOnly, Category = "Action")
		EActionCategory Category;

		UPROPERTY(EditAnyWhere, BlueprintReadOnly, Category = "Action")
		FActionOutcome WinOutcome;

		UPROPERTY(EditAnyWhere, BlueprintReadOnly, Category = "Action")
		FActionOutcome DrawOutcome;

		UPROPERTY(EditAnyWhere, BlueprintReadOnly, Category = "Action")
		FActionOutcome LoseOutcome;
	
	};
