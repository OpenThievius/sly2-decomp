#include "sly2.h"
#include "geom.h"
#include "lsg.h"
extern "C" int ClsgClipEdgeToObjectPruned(GEOM *pgeom, void *pbsp, QW posA, QW posB, int clsgMax, LSG *alsg);
extern "C" int ClsgClipEdgeToObject(GEOM *pgeom, QW posA, QW posB, int clsgMax, LSG *alsg)
{
    return ClsgClipEdgeToObjectPruned(pgeom, pgeom->bsp.absp, posA, posB, clsgMax, alsg);
}
