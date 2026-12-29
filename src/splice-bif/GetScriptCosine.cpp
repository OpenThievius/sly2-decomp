#include "sly2.h"
#include "cref.h"
#include "splicebuiltins.h"
struct CFrame;

// Script built-in: the cosine of an angle in radians.
extern "C" CRef GetScriptCosine(int count, CRef *arguments, CFrame *frame)
{
    return CallScriptMathFunction(arguments, SCRIPT_MATH_COSINE);
}
