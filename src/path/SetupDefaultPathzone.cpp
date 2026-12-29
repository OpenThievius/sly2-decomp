// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "alloc.h"
#include "sw.h"
#include "ps2inline.h"
#include "pathzone.h"
struct CGVDEF { VECTOR pos; int ccgv; int aicgv[3]; };
struct CGFDEF { int aicgv[3]; };
extern CGVDEF g_acgvdefDefault[];
extern CGFDEF g_aicgvDefaultFace[];
extern SW g_sw;
extern "C" void *AllocateZeroedFrontMemory(ALLOCREQ *);
extern "C" void *PvAllocSwImpl__Fi(ALLOCREQ *);
void HookupCg(CG *);

/* builds the default graph: the vertices of g_acgvdefDefault with their edge lists, the two faces of g_aicgvDefaultFace and one BSP line between them */
extern "C" void SetupDefaultPathzone(PATHZONE *ppathzone)
{
    ALLOCREQ req;
    int i;
    ppathzone->cg.ccgv = 4;
    req.cb = 4 * sizeof(CGV);
    req.cbAlign = 0x10;
    ppathzone->cg.acgv = (CGV *)AllocateZeroedFrontMemory(&req);
    for (i = 0; i < ppathzone->cg.ccgv; i++) {
        CGVDEF *pdef = &g_acgvdefDefault[i];
        CGV *pcgv = &ppathzone->cg.acgv[i];
        pcgv->pos = *(QW *)&pdef->pos;
        int ccgv = pdef->ccgv;
        pcgv->cedge = ccgv;
        req.cb = ccgv * sizeof(CGVEDGE) + sizeof(CGVEDGE);
        req.cbAlign = 0x10;
        pcgv->aedge = (CGVEDGE *)PvAllocSwImpl__Fi(&req);
        for (int iedge = 0; iedge < pcgv->cedge; iedge++) {
            CGVEDGE *pedge = &pcgv->aedge[iedge];
            pedge->pcgvTo = &ppathzone->cg.acgv[pdef->aicgv[iedge]];
        }
    }
    ppathzone->cg.ccgf = 2;
    req.cb = 2 * sizeof(CGF);
    req.cbAlign = 0x10;
    ppathzone->cg.acgf = (CGF *)AllocateZeroedFrontMemory(&req);
    for (int icgf = 0; icgf < ppathzone->cg.ccgf; icgf++) {
        CGV **ppcgv = ppathzone->cg.acgf[icgf].apcgv;
        int *picgv = g_aicgvDefaultFace[icgf].aicgv;
        for (i = 0; i < 3; i++)
            *ppcgv++ = &ppathzone->cg.acgv[*picgv++];
    }
    ppathzone->cg.ccge = 1;
    req.cb = sizeof(CGE);
    req.cbAlign = 0x10;
    CGE *pcge = (CGE *)AllocateZeroedFrontMemory(&req);
    ppathzone->cg.acge = pcge;
    float component = Sqrt(2.0f) * 0.5f;
    pcge->aicge[0] = CGE_LEAF | CGE_LEAF_INSIDE | 1;
    pcge->aicge[1] = CGE_LEAF | CGE_LEAF_INSIDE | 0;
    pcge->gDist = 0;
    pcge->xNormal = component;
    pcge->yNormal = -component;
    HookupCg(&ppathzone->cg);
    ppathzone->stamp = ++g_sw.stamp;
}
