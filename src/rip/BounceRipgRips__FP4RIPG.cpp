// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "rip.h"
#include "oxa.h"
#include "geom.h"
#include "lsg.h"
#include "alloc.h"
#include "clock.h"

/* a node of a shape's BSP; PruneBsp copies the ones a sphere reaches */
struct BSP {
    BSP *pbspNeg;
    BSP *pbspPos;
    void *ppln;
};

/* a RIP with the virtual after RIP's own: told of a shape it runs into, it returns whether that ended its move */
struct BOUNCERIP : RIP {
    virtual int Bounce(GEOM *pgeom, QW pos, QW normal);
};

extern "C" {
void *CStackFrame_Construct(void *);
void CStackFrame_Destructor(void *, int);
int ClsgClipEdgeToObjectPruned(GEOM *, BSP *, QW, QW, int, LSG *);
int FIsBasicDerivedFrom(SO *, int);
int FIsDlEmpty__FP2DL(DL *);
int PruneBsp__FP3BSPP6VECTORfPP3BSP(BSP *, BSP *, QW, float, int *, BSP **);
void *PvAllocStackImpl__Fi(ALLOCREQ *);
}

/* takes room for c elements of cb bytes, aligned to cbAlign, from the current stack frame */
static inline void *PvAllocStack(int c, int cb, int cbAlign)
{
    ALLOCREQ req;
    req.cb = c * cb;
    req.cbAlign = cbAlign;
    return PvAllocStackImpl__Fi(&req);
}

extern "C" void BounceRipgRips__FP4RIPG(RIPG *pripg)
{
    if (pripg->kind != 1)
        return;
    for (OX *pox = pripg->poxa->first; pox != 0; pox = pox->next) {
        OXA *poxa = pox->pso->poxa;
        if (poxa->grf & 4)
            continue;
        int fBasic = FIsBasicDerivedFrom(poxa->owner, 0x59);
        DLI dliGeom;
        PushDli(&dliGeom, &pox->pso->poxa->dlGeom);
        for (GEOM *pgeom = (GEOM *)PvStep(&dliGeom); pgeom != 0; pgeom = (GEOM *)PvStep(&dliGeom)) {
            if ((pgeom->grf & (0x8000L << 33)) && !fBasic)
                continue;
            char frame[16];
            CStackFrame_Construct(frame);
            BSP *apbsp[1];
            long grf = pgeom->grf;
            apbsp[0] = 0;
            if (!(grf & (0x8000L << 34))) {
                int cbspGeom = pgeom->bsp.field_0x4;
                int cbspMax = 0x1555;
                if (cbspGeom <= 0x1554)
                    cbspMax = cbspGeom;
                int cbsp = cbspMax;
                apbsp[0] = (BSP *)PvAllocStack(cbspMax, sizeof(BSP), 0x10);
                if (PruneBsp__FP3BSPP6VECTORfPP3BSP(pgeom->bsp.absp, (BSP *)0x7FFFFFFF, pripg->poxa->posCenter, pripg->poxa->sRadius, &cbsp, apbsp) != 2) {
                    CStackFrame_Destructor(frame, 2);
                    continue;
                }
                apbsp[0]--;
            }
            DLI dliRip;
            PushDli(&dliRip, &pripg->rips);
            for (BOUNCERIP *prip = (BOUNCERIP *)PvStep(&dliRip); prip != 0; prip = (BOUNCERIP *)PvStep(&dliRip)) {
                if (g_2dded0.t <= prip->tStart)
                    continue;
                LSG alsg[4];
                int clsg = ClsgClipEdgeToObjectPruned(pgeom, apbsp[0], prip->posPrev, prip->pos, 4, alsg);
                for (int ilsg = 0; ilsg < clsg; ilsg++) {
                    if (alsg[ilsg].as[0] != 0.0f) {
                        LSG *plsg = &alsg[ilsg];
                        if (prip->Bounce(pgeom, plsg->apos[0], plsg->anormal[0]))
                            break;
                    }
                }
            }
            PopDli(&dliRip);
            CStackFrame_Destructor(frame, 2);
        }
        PopDli(&dliGeom);
    }
    if (FIsDlEmpty__FP2DL(&pripg->rips))
        pripg->Remove();
}
