#include "sly2.h"
#include "cref.h"
#include "splicebuiltins.h"
struct CFrame;

// Script built-in: the square root of a number.
extern "C" CRef GetScriptSquareRoot(int count, CRef *arguments, CFrame *frame)
{
    return CallScriptMathFunction(arguments, SCRIPT_MATH_SQUARE_ROOT);
}
