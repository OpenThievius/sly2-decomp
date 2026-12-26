#include "sly2.h"
#include "geom.h"
extern "C" int ClsgClipEdgeToBsp(void *, int, QW, QW, int, int);
extern "C" int ClsgClipEdgeToSphere__FP6VECTORfT0T0iP3LSG(QW, float, QW, QW, int, int);
extern "C" int ClsgClipEdgeToObjectPruned(GEOM *pgeom, void *pbsp, QW posA, QW posB, int clsgMax, int alsg)
{
    if (pbsp != 0)
        return ClsgClipEdgeToBsp(pbsp, 0x7FFFFFFF, posA, posB, clsgMax, alsg);
    if (pgeom->grf & (0x8000UL << 34))
        return ClsgClipEdgeToSphere__FP6VECTORfT0T0iP3LSG(pgeom->pxf->matWorld.row[3], pgeom->radius, posA, posB, clsgMax, alsg);
    return 0;
}
