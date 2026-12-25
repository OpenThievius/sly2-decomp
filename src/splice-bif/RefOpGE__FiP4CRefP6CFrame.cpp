#include "sly2.h"
#include "cref.h"
struct CFrame;
// How RefCmp compares its two numbers.
enum ScriptComparison {
    SCRIPT_COMPARE_LESS,
    SCRIPT_COMPARE_LESS_OR_EQUAL,
    SCRIPT_COMPARE_GREATER,
    SCRIPT_COMPARE_GREATER_OR_EQUAL
};
extern "C" CRef RefCmp(CRef *, int);

// Script built-in: whether the first number is >= the second.
CRef RefOpGE__FiP4CRefP6CFrame(int count, CRef *arguments, CFrame *frame)
{
    return RefCmp(arguments, SCRIPT_COMPARE_GREATER_OR_EQUAL);
}
