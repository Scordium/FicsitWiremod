#pragma once
#include "CircuitryNumberFilterRule.h"
#include "FilterRule.h"

#include "CircuitryColorFilterRule.generated.h"

USTRUCT(Blueprintable, BlueprintType)
struct FCircuitryColorFilterRule : public FCircuitryFilterRule
{
	GENERATED_BODY()

public:

	UPROPERTY(BlueprintReadWrite, SaveGame)
	FCircuitryNumberFilterRule FilterR;

	UPROPERTY(BlueprintReadWrite, SaveGame)
	FCircuitryNumberFilterRule FilterG;

	UPROPERTY(BlueprintReadWrite, SaveGame)
	FCircuitryNumberFilterRule FilterB;

	UPROPERTY(BlueprintReadWrite, SaveGame)
	FCircuitryNumberFilterRule FilterA;

	UPROPERTY(BlueprintReadWrite, SaveGame)
	TEnumAsByte<ECircuitryFilterMultiRuleType> FilterType = CFRT_OR;

	bool CheckFilterMatch(const FLinearColor& Other, bool IfUnused = false) const
	{
		if(!RuleUsed) return IfUnused;

		switch (FilterType)
		{
		case CFRT_OR: return FilterR.CheckFilterMatch(Other.R) || FilterG.CheckFilterMatch(Other.G) || FilterB.CheckFilterMatch(Other.B) || FilterA.CheckFilterMatch(Other.A);
		case CFRT_AND: return FilterR.CheckFilterMatch(Other.R, true) && FilterG.CheckFilterMatch(Other.G, true) && FilterB.CheckFilterMatch(Other.B, true) && FilterA.CheckFilterMatch(Other.A, true);
		default: return false;
		}
	}

	void FilterValues(TArray<FLinearColor>& Values)
	{
		if (!RuleUsed) return;
		if (Values.IsEmpty()) return;
		
		int CurrentIndex = 0;
		while (CurrentIndex < Values.Num())
		{
			auto MatchesFilter = CheckFilterMatch(Values[CurrentIndex]);
			
			if (MatchesFilter)
				CurrentIndex++;
			else
				Values.RemoveAt(CurrentIndex);
		}
	}
};
