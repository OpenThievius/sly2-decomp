#include "cg.h"

extern "C" const float RO_002C0C00; /* the tolerance: a point this near to a line is on it */

extern "C" int CbskFromG(float gDist)
{
    float epsilon = RO_002C0C00;
    if (epsilon < gDist) {
        return CBSK_Front;
    }
    if (gDist < -epsilon) {
        return CBSK_Back;
    }
    return CBSK_On;
}
