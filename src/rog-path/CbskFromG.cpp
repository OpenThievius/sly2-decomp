#include "cg.h"

extern "C" const float g_sPcgtEpsilon; /* the tolerance: a point this near to a line is on it */

extern "C" int CbskFromG(float gDist)
{
    float epsilon = g_sPcgtEpsilon;
    if (epsilon < gDist) {
        return CBSK_Front;
    }
    if (gDist < -epsilon) {
        return CBSK_Back;
    }
    return CBSK_On;
}
