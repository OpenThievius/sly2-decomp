#include "sly2.h"
#include "cref.h"
#include "splicebuiltins.h"
struct CFrame;

// Script built-in: an angle in radians wrapped into one turn.
extern "C" CRef WrapScriptAngle(int count, CRef *arguments, CFrame *frame)
{
    return CallScriptMathFunction(arguments, SCRIPT_MATH_WRAP_ANGLE);
}
