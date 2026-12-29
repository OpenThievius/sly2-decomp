#include "lo.h"
#include "xf.h"
#define FLT_MAX 3.4028235e38f
extern f32 g_ptXfRangeNone[];
/* Clears the transform's sub word; except for some kinds, also sets its range to -FLT_MAX and points the range at g_ptXfRangeNone. */
extern "C" void InvalidateXfSegment(LO *plo, XF *pxf)
{
    switch (pxf->kind) {
    case 0: case 1: case 2: case 3:
    case 13: case 14: case 15: case 16:
    case 20: case 21:
        break;
    default:
        pxf->tMax = -FLT_MAX;
        pxf->ptMax = g_ptXfRangeNone;
        pxf->tMin = -FLT_MAX;
        pxf->ptMin = g_ptXfRangeNone;
        break;
    }
    pxf->sub = 0;
    plo->SetGrfField(4);
}
