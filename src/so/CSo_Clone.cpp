// SPDX-License-Identifier: GPL-3.0-or-later
// CSo_Clone: copy a solid object from its template, then give the copy its own allocations and relocate the pointers into it.
#include "sly2.h"
#include "so.h"
#include "xf.h"
#include "act.h"
#include "geom.h"
#include "phys.h"
#include "link.h"
#include "alloc.h"

/* what a transform of kind 15 mirrors, and the transform it drives (LoadXfMirrors) */
struct XFMIRROR { XF *pxfSource; XF *pxfTarget; int fPosition; int fRotation; };

/* the 0xE0-byte record of a transform of kind 13: it begins with four pointers, two of them to the transforms that share it */
struct XFCHAIN {
    void *pv0;
    XF *pxf4;
    XF *pxf8;
    void *pvC;
};

struct XFSET;

/* one 0x70-byte link of an XFSET, bound to one transform */
struct XFLINK {
    u8 unknown_0x0[0x60];
    /* 0x60 */ XFSET *pset;
    /* 0x64 */ XF *pxf;
    u8 unknown_0x68[0x8];
};

/* what the transforms of kind 16 share: an array of links */
struct XFSET {
    /* 0x0 */ s32 clink;
    /* 0x4 */ XFLINK *alink;
    u8 unknown_0x8[0x48];
};

extern "C" {
void CLo_Clone(SO *pso, SO *psoBase);
void *PvAllocSwCopyImpl__FiPv(ALLOCREQ *preq, void *pvSource);
void *PvAllocStackImpl__Fi(ALLOCREQ *preq);
void *CStackFrame_Construct(void *pframe);
void CStackFrame_Destructor(void *pframe, int grf);
ACT *PactClone(ACT *pact, SO *pso, XF *pxf);
void InsertXfAct(SO *pso, XF *pxf, ACT *pact);
void CloneGlobset(void *pglobset, SO *pso, SO *psoBase);
void ClearDle__FP3DLE(void *pdle);
void CloneGeom(GEOMSHAPE *pgeom, int grf, GEOMSHAPE *pgeomOut);
void CloneBspc__FP4GEOMP4BSPCT0T1(void *pbspcBase, GEOMSHAPE *pgeomBase, void *pbspc, GEOMSHAPE *pgeom);
void AddSoGeomsToOxa(SO *pso);
void func_001F2500(SO *pso);
extern XF D_002C44F0;
}

/* copy cb bytes of pvSource into the world's heap, 16-byte aligned, through the caller's request */
static inline void *PvAllocSwCopy(int cb, void *pvSource, ALLOCREQ *preq)
{
    preq->cb = cb;
    preq->cbAlign = 0x10;
    return PvAllocSwCopyImpl__FiPv(preq, pvSource);
}

/* cb bytes on the allocators' stack, 16-byte aligned, through the caller's request */
static inline void *PvAllocStack(ALLOCREQ *preq, int cb)
{
    preq->cb = cb;
    preq->cbAlign = 0x10;
    return PvAllocStackImpl__Fi(preq);
}

extern "C" void CSo_Clone(SO *pso, SO *psoBase)
{
    OXA *poxa = pso->poxa;
    LO *ploChildEnd = pso->ploChildEnd;
    DL dlChild = pso->dlChild;
    int ixf = 0;
    CLo_Clone(pso, psoBase);
    pso->poxa = poxa;
    pso->dlChild = dlChild;
    pso->ploChildEnd = ploChildEnd;
    pso->field_0x134 = 0;

    ALLOCREQ req;
    pso->axf = (XF *)PvAllocSwCopy(pso->cxf * sizeof(XF), pso->axf, &req);
    for (; ixf < pso->cxf; ixf++) {
        XF *pxf = &pso->axf[ixf];
        pso->Slot52(psoBase, &pxf->pxfParent);
        switch (pxf->kind) {
        case 4:
            pso->Slot52(psoBase, &pxf->pxfmirror);
            break;
        case 0xD: {
            XFMIRROR *pmirrorSource = pxf->pxfmirror;
            XFCHAIN *pchain = (XFCHAIN *)PvAllocSwCopy(0xE0, pmirrorSource, &req);
            pso->Slot52(psoBase, &pchain->pv0);
            pso->Slot52(psoBase, &pchain->pxf4);
            pso->Slot52(psoBase, &pchain->pxf8);
            pso->Slot52(psoBase, &pchain->pvC);
            pchain->pxf4->pxfmirror = (XFMIRROR *)pchain;
            pchain->pxf8->pxfmirror = (XFMIRROR *)pchain;
            break;
        }
        case 0xF: {
            XFMIRROR *pmirrorSource = pxf->pxfmirror;
            XFMIRROR *pmirror = (XFMIRROR *)PvAllocSwCopy(sizeof(XFMIRROR), pmirrorSource, &req);
            pxf->pxfmirror = pmirror;
            if (pmirror->pxfSource != &D_002C44F0)
                pso->Slot52(psoBase, &pmirror->pxfSource);
            pso->Slot52(psoBase, &pmirror->pxfTarget);
            break;
        }
        case 0x10: {
            XFLINK *plink = (XFLINK *)pxf->pxfmirror;
            XFSET *pset = plink->pset;
            if (plink == pset->alink) {
                pset = (XFSET *)PvAllocSwCopy(sizeof(XFSET), pset, &req);
                pset->alink = (XFLINK *)PvAllocSwCopy(pset->clink * sizeof(XFLINK), pset->alink, &req);
                for (int ilink = 0; ilink < pset->clink; ilink++) {
                    XFLINK *plinkNew = &pset->alink[ilink];
                    plinkNew->pset = pset;
                    pso->Slot52(psoBase, &plinkNew->pxf);
                    plinkNew->pxf->pxfmirror = (XFMIRROR *)plinkNew;
                }
            }
            break;
        }
        }

        ACT *pactFirst = pxf->pactFirst;
        ACT *pact;
        if (pactFirst != 0) {
            int cact = 0;
            pact = pactFirst;
            do {
                pact = pact->pactNext;
                cact++;
            } while (pact != 0);
            u8 frame[16];
            CStackFrame_Construct(frame);
            ACT **apact = (ACT **)PvAllocStack(&req, cact * 4);
            int iactFill = 0;
            for (pact = pxf->pactFirst; pact != 0; pact = pact->pactNext)
                apact[iactFill++] = pact;
            pxf->pactFirst = 0;
            for (int iact = cact - 1; iact >= 0; iact--)
                InsertXfAct(pso, pxf, PactClone(apact[iact], pso, pxf));
            CStackFrame_Destructor(frame, 2);
        }
    }

    pso->Slot52(psoBase, &pso->pxfLinear);
    pso->Slot52(psoBase, &pso->pxfAngular);
    pso->Slot52(psoBase, &pso->pxfRoot);
    CloneGlobset(&pso->globset, pso, psoBase);
    int cgeomExtra = pso->Slot63();
    pso->ageom = (GEOM *)PvAllocSwCopy((pso->cgeom + cgeomExtra) * sizeof(GEOM), pso->ageom, &req);
    for (int igeom = 0; igeom < pso->cgeom; igeom++) {
        GEOM *pgeom = &pso->ageom[igeom];
        pso->Slot52(psoBase, pgeom);
        pgeom->pso = pso;
        ClearDle__FP3DLE(&pgeom->pgeomNext);
        GEOMSHAPE *pshape = &pgeom->shapeWorld;
        GEOMSHAPE shape;
        CloneGeom(pshape, 0, &shape);
        *pshape = shape;
        GEOM *pgeomBase = &psoBase->ageom[igeom];
        CloneBspc__FP4GEOMP4BSPCT0T1(pgeomBase->field_0x68, &pgeomBase->shapeWorld, pgeom->field_0x68, pshape);
        GEOMLVO *plvoBase = pgeom->plvo;
        if (plvoBase != 0) {
            GEOMLVO *plvo = (GEOMLVO *)PvAllocSwCopy(sizeof(GEOMLVO), plvoBase, &req);
            pgeom->plvo = plvo;
            pgeom->plvo->avel = (VECTOR *)PvAllocSwCopy(pgeom->shapeLocal.cpos * sizeof(VECTOR), plvo->avel, &req);
            pgeom->plvo->field_0x4 = (VECTOR *)PvAllocSwCopy(pgeom->shapeLocal.cpos * sizeof(VECTOR), pgeom->plvo->field_0x4, &req);
            pgeom->plvo->atri = (GEOMTRI *)PvAllocSwCopy(pgeom->shapeLocal.csurf * sizeof(GEOMTRI), pgeom->plvo->atri, &req);
        }
    }

    if (pso->pphys != 0) {
        PHYS *pphys = (PHYS *)PvAllocSwCopy(sizeof(PHYS), pso->pphys, &req);
        pso->pphys = pphys;
        LINK *plink = pphys->plink;
        if (plink != 0) {
            pso->pphys->plink = (LINK *)PvAllocSwCopy(sizeof(LINK), plink, &req);
            pso->pphys->plink->pso = pso;
        }
    }
    if ((int)(pso->grfo >> 60) & 1)
        AddSoGeomsToOxa(pso);
    func_001F2500(pso);
}
