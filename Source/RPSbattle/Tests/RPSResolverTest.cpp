#include "Misc/AutomationTest.h"
#include "Combat/RPSResolver.h"

namespace
{
	struct FResolveCase
	{
		ERPSGesture GestureA;
		ERPSGesture GestureB;
		ERPSOutcome Expected;
		float	    ExpectedMultiplier;
	};

	const FResolveCase GResolveCases[] = {
		{ERPSGesture::Strike,ERPSGesture::Strike,ERPSOutcome::Clash,  0.5f},
		{ERPSGesture::Strike,ERPSGesture::Feint, ERPSOutcome::Hit,    1.0f},
		{ERPSGesture::Strike,ERPSGesture::Guard, ERPSOutcome::Counter,1.0f},

		{ERPSGesture::Feint,ERPSGesture::Feint, ERPSOutcome::Clash,   0.5f},
		{ERPSGesture::Feint,ERPSGesture::Strike,ERPSOutcome::Counter, 1.0f},
		{ERPSGesture::Feint,ERPSGesture::Guard, ERPSOutcome::Hit,     1.0},

		{ERPSGesture::Guard,ERPSGesture::Guard, ERPSOutcome::Clash,   0.5f},
		{ERPSGesture::Guard,ERPSGesture::Strike,ERPSOutcome::Hit,     1.0f},
		{ERPSGesture::Guard,ERPSGesture::Feint, ERPSOutcome::Counter, 1.0f},
	};
	
}

IMPLEMENT_COMPLEX_AUTOMATION_TEST(
	FResolverComplexSanityCheck,
	"RPSbattle.Combat.Resolve",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

	void FResolverComplexSanityCheck::GetTests(TArray<FString>& UITestName,TArray<FString>& TestParameters) const
{
	UITestName.Add(TEXT("Strike vs Strike"));	TestParameters.Add(TEXT("0"));
	UITestName.Add(TEXT("Strike vs Feint"));	TestParameters.Add(TEXT("1"));
	UITestName.Add(TEXT("Strike vs Guard"));	TestParameters.Add(TEXT("2"));

	UITestName.Add(TEXT("Feint vs Feint"));		TestParameters.Add(TEXT("3"));
	UITestName.Add(TEXT("Feint vs Strike"));	TestParameters.Add(TEXT("4"));
	UITestName.Add(TEXT("Feint vs Guard"));		TestParameters.Add(TEXT("5"));
	
	UITestName.Add(TEXT("Guard vs Guard"));		TestParameters.Add(TEXT("6"));
	UITestName.Add(TEXT("Guard vs Strike"));	TestParameters.Add(TEXT("7"));
	UITestName.Add(TEXT("Guard vs Feint"));		TestParameters.Add(TEXT("8"));
}

bool FResolverComplexSanityCheck::RunTest(const FString& Parameters)
{
	const int32 Index = FCString::Atoi(*Parameters);
	if (Index < 0 || Index >= UE_ARRAY_COUNT(GResolveCases))
	{
		AddError(FString::Printf(TEXT("Invalid case index: %d"), Index));
		return false;
	}

	const FResolveCase& Case = GResolveCases[Index];

	const FRPSResolveResult Result = URPSResolver::Resolve(Case.GestureA, Case.GestureB);

	TestEqual(
		*FString::Printf(TEXT("Case %d: Outcome"), Index),
		StaticEnum<ERPSOutcome>()->GetNameStringByValue(static_cast<int64>(Result.Outcome)),
		StaticEnum<ERPSOutcome>()->GetNameStringByValue(static_cast<int64>(Case.Expected )));

	TestNearlyEqual(
		*FString::Printf(TEXT("Case %d: DamageMultiplier"), Index),
		Result.DamageMultiplier,
		Case.ExpectedMultiplier,
		0.01f);
	
	return true;
}
	
