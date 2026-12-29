#include "sly2.h"
#include "cref.h"
#include "splicebuiltins.h"
struct CFrame;

// Script built-in: the angle in radians with a given tangent.
extern "C" CRef GetScriptArcTangent(int count, CRef *arguments, CFrame *frame)
{
    return CallScriptMathFunction(arguments, SCRIPT_MATH_ARC_TANGENT);
}
