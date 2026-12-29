#include "sly.h"
#include "asegmsg.h"
#include "wkr.h"
#include "sma.h"
#include "goals.h"
struct SW;
struct JMP;
/* a vector as this handler clears it: the fourth word is left alone */
struct VECTORCLEAR {
    float x, y, z, w;
    void Clear() { x = y = z = 0; }
} __attribute__((aligned(16)));
/* the data of message 11 */
struct WKRMSG { u8 unknown_0x0[4]; SLY *psly; WKR *pwkr; };
extern "C" {
struct JT;
void HandleJtMessage(JT *pjt, int msg, void *pv);
void SetJtJtcs(SLY *, int);
void SetJtState(SLY *, int, int);
void SetJmpState(JMP *pjmp, int kind, int param, void *pvBody);
void DemoteAsegaXfAct(ASEGA *, SLY *, void *);
void DemoteAsegaXfActs(ASEGA *, SLY *, int, void *);
struct LO;
s128 PosLoWorld(LO *plo);
int SpewGuardQueuedPrize(STEPGUARD *, QW);
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
int PloFindSwObject_thunk(void *, int, int, SLY *);
void func_001424E0(SLY *pjt, s32 request, s32 ptarget, s32 sidDefault);
int FindStepGoal(STEPGUARD *, int);
void GoalAnimLeap_SetState(int, int);
struct HITFX *SpawnSwHitFx(SW *sw, int kind, QW pos, LO *arg);
void SetGadgetSlotLo(SLY *, GADGETSLOT *, int);
extern SW g_sw[];
extern char g_axffilterSlyMessage[];
extern char D_002BF2B8[];
}

extern "C" void HandleSlyMessage(SLY *psly, int msg, void *pv)
{
    HandleJtMessage(psly, msg, pv);
    switch (msg) {
    case 3:
        if (pv == psly->pasegaJtcs) {
            if (psly->jtcs == 10)
                SetJtJtcs(psly, 2);
            else
                SetJtJtcs(psly, -1);
        } else if (pv == psly->field_0x1030) {
            switch (psly->jts) {
            case 9:
            case 11:
                SetJtState(psly, 0, -1);
                break;
            case 7:
            case 21:
                psly->field_0x1038 = -1;
                break;
            case 5:
                if (psly->field_0x18D0 < 10) {
                    if (psly->field_0x18D0 >= 8)
                        SetJtState(psly, 5, 4);
                }
                break;
            }
        }
        break;
    case 9: {
        ASEGMSG *pmsg = (ASEGMSG *)pv;
        if (pmsg->pasega == psly->field_0x1030 || pmsg->pasega == psly->pasegaJtcs || (psly->field_0x1034 && pmsg->pasega == ((SMA *)psly->field_0x1034)->pasega)) {
            switch (pmsg->event) {
            case 0x16E:
                DemoteAsegaXfAct(psly->pasegaJtcs, psly, psly->field_0x10B8);
                break;
            case 0x16F:
                DemoteAsegaXfActs(psly->pasegaJtcs, psly, 3, g_axffilterSlyMessage);
                break;
            case 0x170:
                DemoteAsegaXfActs(psly->pasegaJtcs, psly, 3, D_002BF2B8);
                break;
            case 0x164:
                psly->field_0x18E4 = 1;
                break;
            case 0x166:
                psly->field_0x18E8 = 1;
                break;
            case 0x165:
                if (psly->field_0x18EC) {
                    switch (psly->jtcs) {
                    case 12:
                    case 14:
                    case 16:
                    case 18:
                    case 20:
                        SetJtState(psly, 5, 6);
                        break;
                    case 13:
                    case 15:
                    case 17:
                    case 19:
                    case 21:
                        SetJtState(psly, 5, 7);
                        break;
                    }
                }
                break;
            case 0x167:
                if (psly->field_0x10DC && psly->field_0x1BD4) {
                    int ptarget = SpewGuardQueuedPrize(psly->field_0x10DC, PosLoWorld(psly));
                    if (ptarget && !FIsBasicDerivedFrom((BASIC *)ptarget, 0x5B) && !FIsBasicDerivedFrom((BASIC *)ptarget, 0x5D)) {
                        int request = PloFindSwObject_thunk(g_sw, 1, 0x282, psly);
                        psly->field_0x1BCC = ptarget;
                        func_001424E0(psly, request, ptarget, -1);
                    }
                }
                break;
            case 0x173: {
                psly->field_0x1D2C = 1;
                ((VECTORCLEAR *)&psly->velGoal)->Clear();
                psly->Slot35(psly->velGoal);
                int leap = FindStepGoal(psly->field_0x10DC, GOALCID_Grab);
                if (leap)
                    GoalAnimLeap_SetState(leap, 4);
                break;
            }
            case 0x174: {
                int leap = FindStepGoal(psly->field_0x10DC, GOALCID_Grab);
                if (leap)
                    GoalAnimLeap_SetState(leap, 6);
                break;
            }
            case 0x16D:
                SpawnSwHitFx(g_sw, 0, PosLoWorld(psly), psly);
                break;
            }
        }
        break;
    }
    case 1:
        switch (psly->jts) {
        case 3:
        case 0x16:
            if (psly->ploJtcs == pv)
                SetJmpState((JMP *)psly->PvJmp(), 0, 0, 0);
            break;
        case 7:
            if (psly->attachKind < 5) {
                if (psly->attachKind >= 3 && psly->field_0x4D4 == pv)
                    SetJmpState((JMP *)psly->PvJmp(), 0, 0, 0);
            }
            break;
        }
        {
            GADGETSLOT *pslot = psly->aslotSly;
            for (int i = 3; i >= 0; i--, pslot++) {
                if (pslot->plo == pv)
                    SetGadgetSlotLo(psly, pslot, 0);
            }
        }
        break;
    case 11: {
        WKRMSG *pmsg = (WKRMSG *)pv;
        if (pmsg->psly == psly && (pmsg->pwkr->flags & 2)) {
            int grf = pmsg->pwkr->grftak;
            if (grf & 2) {
                switch (psly->jtcs) {
                case 4:
                case 6:
                case 12:
                case 14:
                case 16:
                case 18:
                case 20:
                    SetJtState(psly, 0, -1);
                    SetJtJtcs(psly, 8);
                    break;
                case 5:
                case 7:
                case 13:
                case 15:
                case 17:
                case 19:
                case 21:
                    SetJtState(psly, 0, -1);
                    SetJtJtcs(psly, 9);
                    break;
                }
            } else if (grf & 4) {
                SetJtState(psly, 0, -1);
                SetJtJtcs(psly, 8);
            }
        }
        break;
    }
    }
}
