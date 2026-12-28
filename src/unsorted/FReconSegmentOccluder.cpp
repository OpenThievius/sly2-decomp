#include "types.h"
#include "geom.h"
extern "C" int FReconSegmentOccluder(void *unused, GEOM *pgeom)
{
    int result = 0;
    if (!(pgeom->grf & 0x1000000000000UL)) result = pgeom->bsp.cbspBound > 0;
    return result;
}
