#include "cref.h"
// How RefCmp compares its two numbers.
enum ScriptComparison {
    SCRIPT_COMPARE_LESS,
    SCRIPT_COMPARE_LESS_OR_EQUAL,
    SCRIPT_COMPARE_GREATER,
    SCRIPT_COMPARE_GREATER_OR_EQUAL
};
extern "C" CRef *RefCmp(CRef *, CRef *, int);

// Script built-in: whether the first number is <= the second.
CRef *RefOpLE(CRef *result, int count, CRef *arguments)
{
    RefCmp(result, arguments, SCRIPT_COMPARE_LESS_OR_EQUAL);
    return result;
}
