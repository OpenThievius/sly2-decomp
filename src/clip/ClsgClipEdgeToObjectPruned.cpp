#include "sly2.h"
#include "geom.h"
#include "lsg.h"
extern "C" int ClsgClipEdgeToBsp(void *, int, QW, QW, int, LSG *);
extern "C" int ClsgClipEdgeToSphere__FP6VECTORfT0T0iP3LSG(QW, float, QW, QW, int, LSG *);
/* Clips the edge against the BSP when there is one, else against the shape if it is a sphere; returns the number of segments. */
extern "C" int ClsgClipEdgeToObjectPruned(GEOM *pgeom, void *pbsp, QW posA, QW posB, int clsgMax, LSG *alsg)
{
    if (pbsp != 0)
        return ClsgClipEdgeToBsp(pbsp, 0x7FFFFFFF, posA, posB, clsgMax, alsg);
    if (pgeom->grf & GEOM_SPHERE)
        return ClsgClipEdgeToSphere__FP6VECTORfT0T0iP3LSG(pgeom->pxf->matWorld.row[3], pgeom->radius, posA, posB, clsgMax, alsg);
    return 0;
}
