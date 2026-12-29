// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "step.h"
#include "jt.h"
#include "jtzap.h"
#include "loot.h"
#include "stepguard.h"
#include "sw.h"
#include "clock.h"
#include "ps2inline.h"
#include "pmfarg.h"
#include "sly.h"
#include "murray.h"
#include "bentley.h"

struct AMB;

extern "C" void SetEmitterUnpositioned(AMB *pamb, LO *palo);
extern "C" {
int func_001A2358(JTZAP *pzap, ZPD *pzpd);
struct Crvl;
s32 SFromCrvlU__FP4CRVLf(Crvl *crvl, s32 length);
void ApplyAsegToHandle(void *paseg, void *palo, int grf, void *ppasega, float t, float svt);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
void DropJtLoot(JT *pjt);
void bevy_camera_follow_activity(void *pmgr, int event, void *parg);
void SetJtZapState(JTZAP *pzap, int state);
void ZapKnockback(JTZAP *pzap);
struct BASIC;
s32 CidGetBasic(BASIC *pbasic);
AMB *NewEmitter(int sfx);
struct LO;
s128 PosLoWorld(LO *plo);
struct HITFX;
struct HITFXDEF;
struct LO;
HITFX *PhitfxSpawn(HITFXDEF *pdef, QW pos, LO *ploTarget);
extern Crvl g_difficulty;
extern char g_jobmgr[];
extern SW g_sw;
extern QW D_002BFB10;
extern QW g_2a2dd0;
extern const PMFCONSTANT D_002A6768;
extern const PMFCONSTANT g_pmfUpdateUbgSgs;
extern const PMFCONSTANT D_002A6778;
extern const PMFCONSTANT D_002A6780;
extern const PMFCONSTANT g_pmfWarpZapToSafePoint;
void SetZapContinuation(JTZAP *pzap, PMFARG continuation);
}

static inline void ClearVector(VECTOR *pvec)
{
    pvec->x = pvec->y = pvec->z = 0.0f;
}

extern "C" int ZapTakeDamage(JTZAP *pzap, ZPD *pzpd)
{
    ZPD zpd;
    int dhealth;
    if (func_001A2358(pzap, pzpd)) {
        if ((u32)(pzap->state - 8) < 5)
            return 0;
        dhealth = -0x8000;
    } else {
        if (pzap->pjt->FInvulnerable(pzpd->grftak))
            return 0;
        if (pzap->pjt->attachKind == 1)
            return ((SO *)pzap->pjt->field_0x4D4)->FAbsorbWkr(pzpd);
        if (pzap->pjt->fNoDamage)
            dhealth = 0;
        else if (pzap->flash == 1)
            dhealth = 0;
        else
            dhealth = SFromCrvlU__FP4CRVLf(&g_difficulty, pzpd->dhealth);
        if (pzpd->grftak == 0x100000) {
            if (*pzap->phealth + dhealth > 0) {
                if (pzap->flash != 1) {
                    pzap->flash = 0;
                    pzap->tPulseStart = pzap->tFlash = g_2dded0.t;
                }
                *pzap->phealth += dhealth;
                if (pzap->pasegHit)
                    ApplyAsegToHandle(pzap->pasegHit, pzap->pjt, 1, &pzap->pasegaHandle, 0.0f, 1.0f);
                PhitfxSpawn(g_sw.phitfxdef2C8, PosLoWorld(pzap->pjt), pzap->pjt);
                return 1;
            }
            zpd = *pzpd;
            pzpd = &zpd;
            pzpd->grftak = 0x200;
            ClearVector(&pzpd->vecKnock);
        }
        if (pzpd->ptarget && FIsBasicDerivedFrom(pzpd->ptarget, CID_STEPGUARD)) {
            int mode = ((STEPGUARD *)pzpd->ptarget)->mode;
            if (mode == 8 || mode == 0xD)
                dhealth /= 2;
        }
    }
    pzap->pjt->SetMode(3);
    if (pzap->pjt->plootHeld && (pzap->pjt->plootHeld->plootdefSel->fDropOnHit || *pzap->phealth + dhealth <= 0))
        DropJtLoot(pzap->pjt);
    bevy_camera_follow_activity(g_jobmgr, 0xF, pzpd->ptarget);
    pzap->zpd = *pzpd;
    pzap->zpd.dhealth = dhealth;
    SetZapContinuation(pzap, PMF_ARG(D_002A6768, D_002A6768.value));
    {
        int health = *pzap->phealth + pzap->zpd.dhealth;
        *pzap->phealth = health < 0 ? 0 : health;
    }
    if (*pzap->phealth > 0) {
        pzap->flash = 1;
        pzap->tPulseStart = g_2dded0.t;
    }
    switch (pzpd->grftak) {
    case 0x100:
    case 0x200:
        ZapKnockback(pzap);
        if (LaneZInGeneralRegister(pzap->pjt->GetVelocityVec()) > 400.0f) {
            int sfx = -1;
            switch (CidGetBasic(pzap->pjt)) {
            case CID_SLY:
                sfx = 0x69;
                break;
            case CID_BENTLEY:
                sfx = 0x83;
                break;
            case CID_MURRAY:
                sfx = 0x84;
                break;
            }
            JT *pjt = pzap->pjt;
            SetEmitterUnpositioned(NewEmitter(sfx), pjt);
        }
        SetZapContinuation(pzap, PMF_ARG(g_pmfUpdateUbgSgs, g_pmfUpdateUbgSgs.value));
        break;
    case 0x8000:
        SetJtZapState(pzap, 7);
        SetZapContinuation(pzap, PMF_ARG(D_002A6778, D_002A6778.value));
        break;
    case 0x800:
    case 0x1000:
        pzap->pjt->Slot35(g_2a2dd0);
        pzap->pjt->Slot36(g_2a2dd0);
        SetJtZapState(pzap, pzpd->grftak == 0x800 ? 1 : 2);
        SetZapContinuation(pzap, PMF_ARG(D_002A6780, D_002A6780.value));
        break;
    case 0x2000:
        if (*pzap->phealth > 0) {
            SetJtZapState(pzap, 3);
            SetZapContinuation(pzap, PMF_ARG(g_pmfWarpZapToSafePoint, g_pmfWarpZapToSafePoint.value));
        } else {
            SetJtZapState(pzap, 0xA);
        }
        break;
    case 0x400:
        pzap->pjt->Slot35(D_002BFB10);
        if (*pzap->phealth > 0)
            SetJtZapState(pzap, 4);
        else
            SetJtZapState(pzap, 0xC);
        break;
    case 0x4000:
        if (*pzap->phealth > 0) {
            SetJtZapState(pzap, 5);
            SetZapContinuation(pzap, PMF_ARG(g_pmfWarpZapToSafePoint, g_pmfWarpZapToSafePoint.value));
        } else {
            SetJtZapState(pzap, 0xB);
        }
        break;
    case 0x40:
        ZapKnockback(pzap);
        SetZapContinuation(pzap, PMF_ARG(g_pmfUpdateUbgSgs, g_pmfUpdateUbgSgs.value));
        break;
    }
    PhitfxSpawn(g_sw.phitfxdef2C8, PosLoWorld(pzap->pjt), pzap->pjt);
    return 1;
}
