#include "types.h"
#include "ps2inline.h"
#include "vu0inline.h"
// Whether the vector is shorter than 5.
extern "C" int FIsZeroDv__FP6VECTOR(QW v)
{
    return LaneXInGeneralRegister(SquaredLength(v)) < 25.0f;
}
