#include "dprize.h"
#include "clock.h"
struct CLONEPOOL;
extern "C" {
CLONEPOOL *PpoolFromLoClone(LO *self);
SMA *PsmaApplySm(int, void *, int, int);
struct SMA;
void RetractSma(SMA *psma);
struct SMA;
void SetSmaGoal__FP3SMA3OID(SMA *psma, int oid);
struct SMA;
void SkipSma(SMA *psma, float dt);
void UnlockLeaseOfPlo(CLONEPOOL *pool, LO *plo);
struct LO;
void AttachLo(LO *plo, LO *ploParent, int grf);
extern QW g_dvDprizeGravity;
extern QW g_2a2dd0;
}

extern "C" void SetDprizeDprizes(DPRIZE *pdprize, int state)
{
    int sma = -1;
    if (pdprize->dprizes == state)
        return;
    if (state != DPRIZES_IDLE && state != DPRIZES_EXPIRING)
        AttachLo(pdprize, 0, 0);
    int dprizesOld = pdprize->dprizes;
    if (dprizesOld == DPRIZES_NONE || dprizesOld == DPRIZES_HIDDEN) {
        XF *pxf = pdprize->pxfLinear;
        pdprize->posSpawn = pxf->mat.row[3];
        *(QW *)&pdprize->velocity = pxf->vel;
    }
    switch (state) {
    case DPRIZES_IDLE:
        sma = pdprize->smaGoal != -1 ? pdprize->smaGoal : 0x184;
        pdprize->field_0x190 = g_2a2dd0;
        break;
    case DPRIZES_LAUNCHED:
    case DPRIZES_FALLING:
        sma = 0x183;
        pdprize->field_0x190 = g_dvDprizeGravity;
        break;
    case DPRIZES_HIDDEN: {
        pdprize->tExpire = 3.4028235e38f;
        pdprize->Remove();
        CLONEPOOL *pool = PpoolFromLoClone(pdprize);
        if (pool != 0)
            UnlockLeaseOfPlo(pool, pdprize);
        break;
    }
    case DPRIZES_EXPIRING:
        sma = 0x186;
        pdprize->field_0x190 = g_2a2dd0;
        break;
    }
    switch (state) {
    case DPRIZES_IDLE:
    case DPRIZES_FALLING:
    case DPRIZES_EXPIRING:
        if (pdprize->ploShadow != 0)
            pdprize->ploShadow->Add();
        break;
    default:
        if (pdprize->ploShadow != 0)
            pdprize->ploShadow->Remove();
        break;
    }
    pdprize->dprizes = state;
    pdprize->tDprizes = g_2dded0.t;
    if (sma != -1) {
        if (pdprize->psma == 0) {
            pdprize->psma = PsmaApplySm(pdprize->field_0x164, pdprize, sma, 0);
            pdprize->psma->OnAdd();
            if (pdprize->dtDelay > 0.0f)
                SkipSma(pdprize->psma, pdprize->dtDelay);
        } else {
            SetSmaGoal__FP3SMA3OID(pdprize->psma, sma);
        }
    } else {
        if (pdprize->psma != 0) {
            RetractSma(pdprize->psma);
            pdprize->psma->Slot2();
            pdprize->psma = 0;
        }
    }
}
