// SPDX-License-Identifier: GPL-3.0-or-later
// Whether a walkable face lies within reach of a position, searching outward over the faces that share an edge with the start face.
#include "sly2.h"
#include "types.h"
#include "ps2inline.h"
#include "geom.h"
#include "step.h"
extern "C" void FindClosestPointOnSegment(QW pos, QW lineStart, QW lineEnd, QW *closestOut, float *parameterOut, float *distanceOut);
extern "C" long bevy_physics_motor_2048c8(STEP *pstep, QW pos, GEOM *pgeom, GEOMSURF *psurfStart)
{
    struct Locals { GEOMSURF *apsurf[0x20]; VECTOR posClosest; float dist; } l;
    float reach = pstep->zHullLowest - pstep->vecLocal.z;
    float reachScaled = reach * 1.45f;
    float zWalkable = 0.7f; /* the least normal z of a face that can be walked on */
    int csurf = 1;
    l.apsurf[0] = psurfStart;
    for (int isurf = 0; isurf < csurf; isurf++) {
        GEOMSURF *psurf = l.apsurf[isurf];
        for (int ilist = 0; ilist < 2; ilist++) {
            GEOMEDGE *pedge = ilist == 0 ? psurf->apedgeFirst[0] : psurf->apedgeFirst[1];
            while (pedge) {
                FindClosestPointOnSegment(pos, pgeom->shapeWorld.apos[pedge->aipos[0]], pgeom->shapeWorld.apos[pedge->aipos[1]], (QW *)&l.posClosest, 0, &l.dist);
                if (reachScaled < l.dist || LaneZInGeneralRegister(pos) + reach < l.posClosest.z) {
                } else {
                    GEOMSURF *psurfOther = &pgeom->shapeWorld.asurf[pedge->aisurf[1 - ilist]];
                    if (zWalkable < ((VECTOR *)&psurfOther->normal)->z)
                        return 1;
                    for (int isurfSeen = 0;; isurfSeen++) {
                        if (isurfSeen >= csurf) {
                            if ((unsigned)csurf < 0x20)
                                l.apsurf[csurf++] = psurfOther;
                            break;
                        }
                        if (psurfOther == l.apsurf[isurfSeen])
                            break;
                    }
                }
                pedge = ilist == 0 ? pedge->apedgeNext[0] : pedge->apedgeNext[1];
            }
        }
    }
    return 0;
}
