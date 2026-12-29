// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "jt.h"
#include "sly.h"
#include "sw.h"
#include "dl.h"
#include "hitfx.h"
#include "asega.h"
#include "asegmsg.h"
#include "sma.h"
#include "clock.h"
#include "carrythrow.h"

/* the payload of messages 4, 5 and 11: an object and the player it concerns */
struct OBJECTMSG {
    void *pv;
    JT *pjt;
};

#define MESSAGE_ANIMATION_EVENT 9
/* the events of the player's animations */
#define EVENT_TAKE_VELOCITY 0x15E
#define EVENT_LOOK_STEER_ON 0x161
#define EVENT_LOOK_STEER_OFF 0x162
#define EVENT_CARRY_ATTACH 0x1C7
#define EVENT_THROW 0x27B
#define EVENT_USE_GADGET 0x27C

extern "C" {
struct JTZAP;
void ZapContinue(JTZAP *zap);
void CarryThrow_SetState(CARRYTHROW *pcarry, int state);
void CarryThrow_Launch(CARRYTHROW *pcarry);
QW VelLoFromAsega(float t, void *plo, ASEGA *asega);
struct LO;
s128 PosLoWorld(LO *plo);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
struct GADGETOBJ;
int FGadgetObjActive(GADGETOBJ *pgadget);
void ReleaseGadgetObj(GADGETOBJ *pgadget);
void RetractAsegaHandle(ASEGA **ppasega);
void SpendJtGadgetPower(JT *, int);
void ApplyAsegToHandle(ASEG *paseg, ALO *paloRoot, float tLocal, float svtLocal, int grfapl, ASEGA **ppasega);
void SetSwGuardsFrozen(SW *sw, int frozen);
void SetSwGuardsMode(void *, int);
struct CLONEPOOL;
LO *PloLeaseCloneObject(CLONEPOOL *ppool, int fTakeInWorld);
void AttachLo(LO *plo, LO *ploParent, int grf);
void HitFx_Remove(HITFX *);
struct CARRYPART;
struct SO;
void Carry_LaunchObject(CARRYPART *pcarry, SO *pso);
void SetAsegaSpeed(ASEGA *asega, f32 speed);
void Carry_Attach(CARRYPART *pcarry, SO *so);
void UnsubscribeLoObject(BASIC *plo, BASIC *ploTarget);
void GoalStack_HandleMessage(void *, int, void *);
struct PO;
void HandlePoMessage(PO *ppo, int msgid, void *pv);
extern SW g_sw;
extern SLY *g_2e1e40;
extern float g_2bcc94;
}

static inline void RemoveJtHitFx(JT *pjt)
{
    DLI iterator;
    PushDli(&iterator, &g_sw.dlHitfx);
    for (HITFX *pfx = (HITFX *)PvFirst(&iterator); pfx != 0; pfx = (HITFX *)PvStep(&iterator)) {
        if (pfx->level == 4 && pfx->source == (LO *)pjt)
            HitFx_Remove(pfx);
    }
    PopDli(&iterator);
}

extern "C" void HandleJtMessage(JT *pjt, int msg, void *pv)
{
    switch (msg) {
    case 3:
        if (pv == pjt->field_0x1030 || (pjt->field_0x1034 != 0 && pv == ((SMA *)pjt->field_0x1034)->pasega)) {
            pjt->field_0x1038 = -1;
            if (pjt->zapState >= 8 && pjt->zapState <= 12) {
                ZapContinue((JTZAP *)pjt->PvZap());
            } else {
                switch (pjt->field_0x11B4) {
                case 5:
                case 6:
                    CarryThrow_SetState((CARRYTHROW *)pjt->PvCarry(), CARRYTHROWS_Aim);
                    break;
                case 1:
                case 2:
                    CarryThrow_SetState((CARRYTHROW *)pjt->PvCarry(), CARRYTHROWS_Hold);
                    break;
                }
            }
        }
        break;
    case MESSAGE_ANIMATION_EVENT: {
        ASEGMSG *pmsg = (ASEGMSG *)pv;
        ASEGA *sender = pmsg->pasega;
        if (sender->paloRoot != (LO *)pjt)
            break;
        switch (pmsg->event) {
        case EVENT_TAKE_VELOCITY: {
            QW velocity = VelLoFromAsega(pmsg->arg, pjt, sender);
            VectorHolder scale = VectorHolderFromFloat(-1.0f);
            pjt->velGoal = VectorScaleX(velocity, scale.m_q);
            QW *rows = (QW *)&pjt->matHeading;
            QW row0 = rows[0];
            QW row1 = rows[1];
            QW row2 = rows[2];
            pjt->Slot35(TransformVector(velocity, row0, row1, row2));
            break;
        }
        case EVENT_LOOK_STEER_ON:
            pjt->fLook = 1;
            break;
        case EVENT_LOOK_STEER_OFF: {
            pjt->fLook = 0;
            QW target = pjt->look;
            pjt->dir = VectorSub(target, PosLoWorld(pjt));
            ((float *)&pjt->dir)[2] = 0.0f;
            break;
        }
        case EVENT_THROW:
            if (pjt->field_0x11B4 != -1)
                CarryThrow_Launch((CARRYTHROW *)pjt->PvCarry());
            break;
        case EVENT_USE_GADGET:
            if (pjt->attachKind != 0xB)
                break;
            if (pjt->field_0x4D4 != 0 && FIsBasicDerivedFrom((BASIC *)pjt->field_0x4D4, 0x64)) {
                void *gadgetObj = pjt->field_0x4D4;
                if (FGadgetObjActive((GADGETOBJ *)gadgetObj))
                    ReleaseGadgetObj((GADGETOBJ *)gadgetObj);
            }
            if (pjt->field_0x130C != 0) {
                if (pjt->field_0x1314 == pjt->field_0x9BC) {
                    RetractAsegaHandle(&pjt->field_0x1310);
                    pjt->field_0x1314 = -1;
                } else {
                    SpendJtGadgetPower(pjt, pjt->field_0x9BC);
                    ApplyAsegToHandle(pjt->field_0x130C, (ALO *)pjt, 0.0f, 1.0f, 8, &pjt->field_0x1310);
                    pjt->field_0x1314 = pjt->field_0x9BC;
                }
            } else if (pjt->field_0x9BC != -1) {
                SpendJtGadgetPower(pjt, pjt->field_0x9BC);
                switch (pjt->field_0x9BC) {
                case 14:
                    SetSwGuardsFrozen(&g_sw, 1);
                    break;
                case 21:
                    SetSwGuardsMode(&g_sw, 0x15);
                    break;
                case 23: {
                    void *clone = PloLeaseCloneObject((CLONEPOOL *)g_2e1e40->field_0x2010, 0);
                    if (clone != 0)
                        AttachLo((LO *)clone, 0, 3);
                    RemoveJtHitFx(pjt);
                    g_sw.tNoticeNext = g_2dded0.t + g_2bcc94;
                    break;
                }
                }
            }
            pjt->field_0x130C = 0;
            pjt->field_0x9BC = -1;
            break;
        case 0x1C8:
            if (pjt->attachKind == 0xC)
                Carry_LaunchObject((CARRYPART *)pjt->PvAttachCarry(), (SO *)pjt->field_0x4D4);
            break;
        case EVENT_CARRY_ATTACH:
            if (pjt->attachKind == 0xC) {
                SetAsegaSpeed((ASEGA *)pjt->field_0x1030, 1.0f);
                Carry_Attach((CARRYPART *)pjt->PvAttachCarry(), (SO *)pjt->field_0x4D4);
            }
            break;
        }
        break;
    }
    case 4: {
        OBJECTMSG *pmsg = (OBJECTMSG *)pv;
        if (pmsg->pjt == pjt) {
            pjt->field_0x108C = pmsg->pv;
            for (int index = 0; index < pjt->cloentry; index++) {
                pjt->aloentry[index].plo->Add();
                pjt->aloentry[index].tSplash = 0.0f;
            }
        }
        break;
    }
    case 5: {
        OBJECTMSG *pmsg = (OBJECTMSG *)pv;
        if (pmsg->pjt == pjt && pmsg->pv == pjt->field_0x108C) {
            pjt->field_0x108C = 0;
            for (int index = 0; index < pjt->cloentry; index++)
                pjt->aloentry[index].plo->Remove();
        }
        break;
    }
    case 1:
        if (pjt->attachKind == 0xB && pjt->field_0x4D4 == pv) {
            UnsubscribeLoObject((BASIC *)pv, pjt);
            pjt->field_0x4D4 = 0;
        }
        break;
    case 11:
        if (((OBJECTMSG *)pv)->pjt == pjt) {
            RetractAsegaHandle(&pjt->field_0x1310);
            pjt->field_0x1314 = -1;
        }
        break;
    }
    GoalStack_HandleMessage(pjt->pgoalstack(), msg, pv);
    HandlePoMessage(pjt, msg, pv);
}
