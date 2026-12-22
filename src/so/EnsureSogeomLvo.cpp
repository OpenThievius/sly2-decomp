// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "alloc.h"
#include "geom.h"
#include "ps2inline.h"
#include "vu0inline.h"

/* a vector in memory */
union VU_QUAD { QW q; VECTOR v; };

extern "C" {
void *CStackFrame_Construct(void *);
void CStackFrame_Destructor(void *, int);
void *PvAllocSwImpl__Fi(ALLOCREQ *);
void *PvAllocSwClearImpl__Fi(ALLOCREQ *);
void *PvAllocStackClearImpl__Fi(ALLOCREQ *);
}

static inline ALLOCREQ *Aligned(ALLOCREQ *preq)
{
    preq->cbAlign = 0x10;
    return preq;
}

/* Allocates the shape's GEOMLVO once: for each face three different vertices taken from its edges, ordered so that their winding
   agrees with the face's normal */
extern "C" void EnsureSogeomLvo(GEOM *pgeom)
{
    VU_QUAD dposFirst;
    VU_QUAD dposSecond;
    VU_QUAD normal;
    char frame[0x10];
    ALLOCREQ req;
    int isurf;
    GEOMTRI *ptri;
    if (pgeom->plvo != 0)
        return;
    CStackFrame_Construct(frame);
    req.cb = sizeof(GEOMLVO);
    pgeom->plvo = (GEOMLVO *)PvAllocSwImpl__Fi(Aligned(&req));
    req.cb = pgeom->shapeWorld.cpos * sizeof(VECTOR);
    pgeom->plvo->avel = (VECTOR *)PvAllocSwClearImpl__Fi(Aligned(&req));
    req.cb = pgeom->shapeWorld.cpos * sizeof(VECTOR);
    pgeom->plvo->field_0x4 = (VECTOR *)PvAllocSwClearImpl__Fi(Aligned(&req));
    req.cb = pgeom->shapeWorld.csurf * sizeof(GEOMTRI);
    pgeom->plvo->atri = (GEOMTRI *)PvAllocSwClearImpl__Fi(Aligned(&req));
    req.cb = pgeom->shapeWorld.csurf * sizeof(int);
    int *acpos = (int *)PvAllocStackClearImpl__Fi(Aligned(&req));
    for (int iedge = 0; iedge < pgeom->shapeWorld.cedge; iedge++) {
        GEOMEDGE *pedge = &pgeom->shapeWorld.aedge[iedge];
        for (int iside = 0; iside < 2; iside++) {
            isurf = pedge->aisurf[iside];
            ptri = &pgeom->plvo->atri[isurf];
            for (int iend = 0; iend < 2; iend++) {
                int ipos = pedge->aipos[iend];
                int i;
                for (i = 0; i < acpos[isurf]; i++) {
                    if (ipos == ptri->aipos[i])
                        break;
                }
                if (i >= acpos[isurf] && i < 3) {
                    ptri->aipos[acpos[isurf]] = ipos;
                    acpos[isurf]++;
                }
            }
        }
    }
    QW *apos = pgeom->shapeLocal.apos;
    for (isurf = 0; isurf < pgeom->shapeWorld.csurf; isurf++) {
        ptri = &pgeom->plvo->atri[isurf];
        GEOMSURF *psurf = &pgeom->shapeLocal.asurf[isurf];
        dposFirst.q = VectorSub(apos[ptri->aipos[1]], apos[ptri->aipos[0]]);
        dposSecond.q = VectorSub(apos[ptri->aipos[2]], apos[ptri->aipos[0]]);
        normal.q = CrossProduct(dposFirst.q, dposSecond.q);
        if (LaneX(DotProduct(normal.q, psurf->normal)) < 0.0f) {
            int ipos = ptri->aipos[1];
            ptri->aipos[1] = ptri->aipos[2];
            ptri->aipos[2] = ipos;
        }
    }
    CStackFrame_Destructor(frame, 2);
}
