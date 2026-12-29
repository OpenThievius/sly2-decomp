// SPDX-License-Identifier: GPL-3.0-or-later
#include "gadgetobj.h"
#include "geom.h"
#include "sw.h"
#include "sly2.h"
#include "vu0inline.h"
#include "stackframe.h"
#include "wkr.h"
#include "util_splice_bif_api.h"
#include "hitfx.h"
extern SW g_sw;
extern int g_acpointBurstRing[];
extern float g_aradBurstElevation[];
extern "C" {
void IntersectSwBoundingSphere(SW *, QW, void *, void *, float, int *, GEOM ***);
QW ComputeDirectionFromAngles(float, float, float);
void AddGadgetBurstWkr(GADGETOBJ *, int, int, QW, QW, int, GEOM **, int, int *, WKR *);
SO *PaloAbsorbWkr(WKR *pwkr);
HITFX *PhitfxSpawn(int, QW, LO *);
struct OXA;
s32 FFilterOxaBasic(OXA *poxaIgnore, GEOM *pgeom);
}
extern "C" void ExplodeGadgetBurst(GADGETOBJ *pgadget, int grftak, int damage, QW origin, float radius)
{
    char frame[0x10];
    WKR awkr[32];
    int cgeom;
    GEOM **ageom;
    CStackFrame_Construct(frame);
    IntersectSwBoundingSphere(&g_sw, origin, (void *)FFilterOxaBasic, pgadget->poxa, radius, &cgeom, &ageom);
    int cwkr = 0;
    for (unsigned int iring = 0; iring < 11; iring++) {
        for (int ipoint = 0; ipoint < g_acpointBurstRing[iring]; ipoint++) {
            QW offset = ComputeDirectionFromAngles(2.0f * (float)ipoint * 3.1415927f / (float)g_acpointBurstRing[iring], g_aradBurstElevation[iring], radius);
            QW pos = VectorAdd(origin, offset);
            AddGadgetBurstWkr(pgadget, grftak, damage, origin, pos, cgeom, ageom, 0x20, &cwkr, awkr);
        }
    }
    for (int igeom = 0; igeom < cgeom; igeom++) {
        QW delta = VectorSub(ageom[igeom]->pxf->matWorld.row[3], origin);
        QW offset = ClampVectorLength(delta, radius);
        QW pos = VectorAdd(origin, offset);
        AddGadgetBurstWkr(pgadget, grftak, damage, origin, pos, cgeom, ageom, 0x20, &cwkr, awkr);
    }
    for (int iwkr = 0; iwkr < cwkr; iwkr++)
        PaloAbsorbWkr(&awkr[iwkr]);
    PhitfxSpawn(g_sw.field_0x402C, origin, pgadget)->level = 1;
    CStackFrame_Destructor(frame, 2);
}
