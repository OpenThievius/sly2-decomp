#include "sly2.h"
#include "cref.h"
struct CFrame;
// The index of RefUfo's table of one-float math functions.
enum UFOK {
    SCRIPT_MATH_SQUARE_ROOT,
    SCRIPT_MATH_SINE,
    SCRIPT_MATH_COSINE,
    SCRIPT_MATH_TANGENT,
    SCRIPT_MATH_ARC_SINE,
    SCRIPT_MATH_ARC_COSINE,
    SCRIPT_MATH_ARC_TANGENT,
    SCRIPT_MATH_WRAP_ANGLE
};
CRef RefUfo__FP4CRef4UFOK(CRef *, UFOK);

// Script built-in: an angle in radians wrapped into one turn.
CRef RefOpRadNormalize__FiP4CRefP6CFrame(int count, CRef *arguments, CFrame *frame)
{
    return RefUfo__FP4CRef4UFOK(arguments, SCRIPT_MATH_WRAP_ANGLE);
}
