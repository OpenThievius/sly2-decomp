#include "sly2.h"
#include "cref.h"
struct CFrame;
// How CompareScriptNumbers compares its two numbers.
enum ScriptComparison {
    SCRIPT_COMPARE_LESS,
    SCRIPT_COMPARE_LESS_OR_EQUAL,
    SCRIPT_COMPARE_GREATER,
    SCRIPT_COMPARE_GREATER_OR_EQUAL
};
extern "C" CRef CompareScriptNumbers(const CRef *arguments, int comparison);

// Script built-in: whether the first number is >= the second.
extern "C" CRef TestScriptGreaterOrEqual(int count, CRef *arguments, CFrame *frame)
{
    return CompareScriptNumbers(arguments, SCRIPT_COMPARE_GREATER_OR_EQUAL);
}
