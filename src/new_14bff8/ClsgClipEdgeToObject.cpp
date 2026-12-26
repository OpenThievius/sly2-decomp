#include "sly2.h"
#include "geom.h"
extern "C" int ClsgClipEdgeToObjectPruned(GEOM *, BSP *, QW, QW, int, int);
int ClsgClipEdgeToObject(GEOM *pgeom, QW a, QW b, int c, int d)
{
    return ClsgClipEdgeToObjectPruned(pgeom, pgeom->bsp.absp, a, b, c, d);
}
