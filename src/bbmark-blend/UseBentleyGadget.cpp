// SPDX-License-Identifier: GPL-3.0-or-later
#include "bentley.h"
#include "gadgetobj.h"
#include "jobmgr.h"
#include "sly2.h"
#include "carrythrow.h"
struct ATTACH;
struct CLONEPOOL;
extern "C" {
extern JOBMGR g_jobmgr;
void bevy_camera_follow_activity(void *mgr, int event, void *arg);
BENTLEYSLOT *PslotBentleyGadget(BENTLEY *pbentley, s32 gadget);
void CarryThrow_SetState(CARRYTHROW *pcarry, int state);
LO *PloLeaseCloneObject(CLONEPOOL *ppool, int fTakeInWorld);
int FGadgetObjKept(GADGETOBJ *pgadget);
void SetGadgetSlotLo(void *, void *, void *);
struct JT;
unsigned GrfbtnJtGadget(JT *pjt, int gadget);
void SetBentleyState(BENTLEY *pbentley, int state);
struct JT;
void SpendJtGadgetPower(JT *jt, int gadget);
void StartAttach(ATTACH *pattach, unsigned kind, LO *ptarget, s32 imember);
void func_00141D38(JT *pjt, s32 gadget);
}
extern "C" void UseBentleyGadget(BENTLEY *pbentley, int gadget)
{
    g_jobmgr.gadget = gadget;
    bevy_camera_follow_activity(&g_jobmgr, 0x3C, pbentley);
    void *plo;
    switch (gadget) {
    case 4:
    case 5:
    case 7:
    case 9:
    case 0xB:
    case 0xD: {
        BENTLEYSLOT *pslot = PslotBentleyGadget(pbentley, gadget);
        if (pbentley->field_0x11B4 >= 4 && pbentley->field_0x11B4 <= 6) {
            CarryThrow_SetState((CARRYTHROW *)pbentley->PvCarry(), CARRYTHROWS_Throw);
            return;
        }
        plo = pslot->plo;
        if (plo != 0) {
            StartAttach((ATTACH *)pbentley->PvAttach(), 0xB, (LO *)plo, 0);
            return;
        }
        pbentley->pslotActive = pslot;
        if (gadget == 7 || gadget == 0xB) {
            GADGETOBJ *pnew = (GADGETOBJ *)PloLeaseCloneObject((CLONEPOOL *)pslot->ppool, 0);
            if (pnew == 0)
                return;
            pnew->gadget = pslot->gadget;
            if (FGadgetObjKept(pnew) != 0) {
                pnew->powner = pbentley;
                SetGadgetSlotLo(pbentley, pslot, pnew);
            }
            pbentley->pgadgetLeased = pnew;
            GrfbtnJtGadget(pbentley, gadget);
            SetBentleyState(pbentley, 0xC);
            CarryThrow_SetState((CARRYTHROW *)pbentley->PvCarry(), CARRYTHROWS_Aim);
            return;
        }
        SpendJtGadgetPower(pbentley, gadget);
        SetBentleyState(pbentley, 6);
        return;
    }
    case 10:
        SpendJtGadgetPower(pbentley, gadget);
        SetBentleyState(pbentley, 0xE);
        return;
    case 8:
        pbentley->field_0x9BC = gadget;
        pbentley->field_0x130C = pbentley->field_0x1874;
        StartAttach((ATTACH *)pbentley->PvAttach(), 0xB, 0, 0);
        return;
    default:
        func_00141D38(pbentley, gadget);
        return;
    }
}
