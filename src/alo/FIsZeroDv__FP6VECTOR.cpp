#include "types.h"
#include "ps2inline.h"
#include "vu0inline.h"
// squared length of a VECTOR passed in one quadword register, under 25 (5 units): the test of a near-zero direction
extern "C" int FIsZeroDv__FP6VECTOR(QW v)
{
    int isZero = 1;
    float squaredLength = LaneXInGeneralRegister(SquaredLength(v));
    if (squaredLength < 25.0f) {
        return isZero;
    }
    isZero = 0;
    return isZero;
}
