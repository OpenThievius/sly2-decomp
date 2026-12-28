// SPDX-License-Identifier: GPL-3.0-or-later
#include "act.h"
#include "alo.h"
#include "asega.h"
#include "sw.h"
#include "sly2.h"
#include "basicvptr.h"
#include "slotheaps.h"
#include "so.h"
struct DIFFICULTY;
extern SW g_sw;


static inline float GFromClq(CLQ *pclq, float g) { return pclq->g0 + g * (pclq->g1 + g * pclq->g2); }
static inline float GLimitLm(LM *plm, float g)
{
    float gMin = plm->gMin;
    float gMax = plm->gMax;
    if (g < gMin)
        g = gMin;
    else if (gMax < g)
        g = gMax;
    return g;
}
/* holds a reference on a handle for the rest of ApplyAseg */
struct ASEGALOCK {
    ASEGA *p;
    ASEGALOCK(ASEGA *pasega) { p = pasega; p->OnAdd(); }
    ~ASEGALOCK() { p->Slot2(); }
};
/* the handle comes from a slot heap, not from new, so its vtable pointer is set here */
extern "C" void AppendDlEntry(DL *pdl, void *pv);
extern "C" {
extern DIFFICULTY g_difficulty;
extern void *D_002CAF48[]; /* the handle's vtable */
extern void *D_002CAF08[]; /* the act kind 0's vtable */
float GetSuck(DIFFICULTY *pdiff);
void SetAsegaSpeed(ASEGA *, float);
void CFramePtr_Assign(void *, void *);
struct SO;
void SetAloRenderedHierarchy(SO *alo, s64 hidden);
void *PvAllocAct(int);
void InsertXfAct(ALO *palo, XF *pxf, ACT *pact);
struct LO;
void FindAsegPartTarget(ASEG *paseg, LO *ploRoot, ASEGPART *ppart, LO **pplo, unsigned *pnTarget);
struct PARTLINK *PvAllocSwPartLink(int cb);
void SetAsegaHandsOff(ASEGA *, int);
void SnapAsega(ASEGA *, int);
void HandleAsegaEventsFF(ASEGA *);
void UpdateAsegaIeaCur__FP5ASEGA(ASEGA *);
}
extern "C" void ApplyAseg(ASEG *paseg, ALO *paloRoot, float tLocal, float svtLocal, int grfapl, ASEGA **ppasega)
{
    ASEGA *pasega = (ASEGA *)PvAllocSlotheapImpl(&g_sw.slotheapAsega);
    memset(pasega, 0, sizeof(*pasega));
    pasega->pframe = 0;
    pasega->psidebag = 0;
    ((BASICVPTR *)pasega)->vtable = D_002CAF48;
    pasega->field_0x5C = 0;
    pasega->paseg = paseg;
    pasega->paloRoot = paloRoot;
    pasega->tLocal = tLocal;
    pasega->grfapl = grfapl;
    pasega->svtMaster = paseg->svtMaster;
    float suck = GetSuck(&g_difficulty);
    pasega->factor = GLimitLm(&paseg->lmSpeed, GFromClq(&paseg->clqSpeed, suck));
    SetAsegaSpeed(pasega, svtLocal);
    AppendDlEntry(&g_sw.dlAsega, pasega);
    AppendDlEntry(&paseg->dlAsega, pasega);
    pasega->OnAdd();
    ASEGALOCK lock(pasega);
    CFramePtr_Assign(pasega, paseg->pframe);
    if (ppasega)
        *ppasega = pasega;
    for (int ichn = 0; ichn < paseg->cchn; ichn++) {
        ASEGCHN *pchn = &paseg->achn[ichn];
        if (pchn->fStrip)
            continue;
        SO *pso;
        XF *pxf;
        BindAsegChn(paseg, paloRoot, pchn, &pso, &pxf);
        if (pxf) {
            SetAloRenderedHierarchy(pso, 0);
            ACTASEG *pact = (ACTASEG *)PvAllocAct(sizeof(ACTASEG));
            pact->act.vtable = D_002CAF08;
            pact->act.kind = 0;
            if (pchn->fAlt)
                pact->panimAlt = pchn->panim;
            else
                pact->panim = pchn->panim;
            pact->act.palo = (ALO *)pso;
            pact->act.pxf = pxf;
            pact->act.priority = paseg->priorityAct;
            pact->act.xfk = (grfapl & 1) ? 7 : 5;
            pact->pasega = pasega;
            pact->pactNext = pasega->pactFirst;
            pasega->pactFirst = pact;
            InsertXfAct((ALO *)pso, pxf, &pact->act);
        }
    }
    for (int ipart = 0; ipart < paseg->cpart; ipart++) {
        ASEGPART *ppart = &paseg->apart[ipart];
        LO *plo;
        unsigned nTarget;
        FindAsegPartTarget(paseg, paloRoot, ppart, &plo, &nTarget);
        if (nTarget) {
            PARTLINK *plink = PvAllocSwPartLink(0x14);
            plink->psink = ppart->psink;
            plink->nTarget = nTarget;
            plink->plo = plo;
            plink->ipart = ppart->ipart;
            plink->pnext = pasega->plink;
            pasega->plink = plink;
            plo->Slot44(ppart->ipart);
        }
    }
    SetAsegaHandsOff(pasega, paseg->handsOff);
    pasega->tTarget = tLocal;
    for (int ievent = 0; ievent < paseg->cevent; ievent++)
        HandleAsegaEvent(pasega, &paseg->aevent[ievent]);
    pasega->tLocal = pasega->tTarget;
    SnapAsega(pasega, (grfapl >> 2) & 1);
    if (grfapl & 2) {
        if (pasega->svtLocal < 0.0f)
            pasega->iea = paseg->iea;
        HandleAsegaEventsFF(pasega);
    } else
        UpdateAsegaIeaCur__FP5ASEGA(pasega);
    pasega->HandleSpliceEvent(2, 0, 0, 0, 0);
}
