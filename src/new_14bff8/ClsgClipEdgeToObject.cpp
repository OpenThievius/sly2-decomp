#include "sly2.h"
#include "geom.h"
extern "C" int ClsgClipEdgeToObjectPruned(GEOM *, BSP *, QW, QW, int, int);
int ClsgClipEdgeToObject(GEOM *pgeom, QW posA, QW posB, int clsgMax, int alsg)
{
    return ClsgClipEdgeToObjectPruned(pgeom, pgeom->bsp.absp, posA, posB, clsgMax, alsg);
}
