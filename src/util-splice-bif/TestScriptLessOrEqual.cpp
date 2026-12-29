#include "cref.h"
// How CompareScriptNumbers compares its two numbers.
enum ScriptComparison {
    SCRIPT_COMPARE_LESS,
    SCRIPT_COMPARE_LESS_OR_EQUAL,
    SCRIPT_COMPARE_GREATER,
    SCRIPT_COMPARE_GREATER_OR_EQUAL
};
extern "C" CRef *CompareScriptNumbers(CRef *, CRef *, int);

// Script built-in: whether the first number is <= the second.
extern "C" CRef *TestScriptLessOrEqual(CRef *result, int count, CRef *arguments)
{
    CompareScriptNumbers(result, arguments, SCRIPT_COMPARE_LESS_OR_EQUAL);
    return result;
}
