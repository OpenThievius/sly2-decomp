// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly.h"
#include "clock.h"
#include "gadgetobj.h"
#include "sly2.h"
#include "carrythrow.h"
#ifndef __mips__
#include "sw.h"
extern SW B_003DD490;
#endif
extern "C" void SetEmitterUnpositioned(AMB *pamb, LO *palo);
extern "C" {
/* what bevy_camera_follow_activity takes; UseSlyGadget puts the gadget used in it */
struct ACT { u8 unknown_0x0[0xC]; int gadget; };
extern ACT B_002DEB30;
#ifdef __mips__
extern float B_003E1BEC;
#else
#define B_003E1BEC (*(float *)&B_003DD490.sTimeScale)
#endif
extern float D_002BF3EC;
extern float D_002BF3F0;
void bevy_camera_follow_activity(void *mgr, int event, void *arg);
void CarryThrow_SetState(CARRYTHROW *pcarry, int state);
struct EXPL;
void SendEmptyMessage(EXPL *target);
int FGadgetObjKept(GADGETOBJ *pgadget);
struct JT;
unsigned GrfbtnJtGadget(JT *pjt, int gadget);
struct AMB;
AMB *NewEmitter(s32 sfxid);
struct CLONEPOOL;
LO *PloLeaseCloneObject(CLONEPOOL *ppool, int fTakeInWorld);
void SetClockRate(CLOCK *, int, float);
struct JMP;
void SetJmpBodyState(JMP *pjmp, int jmpbs, void *param);
void SetJmpState(JMP *pjmp, int kind, int param, void *pvBody);
void SetJtState(SLY *psly, int jtsNew, int jtbsNew);
struct JT;
void SpendJtGadgetPower(JT *jt, int gadget);
struct ATTACH;
void StartAttach(ATTACH *pattach, unsigned kind, LO *ptarget, s32 imember);
struct COUNTEDOBJ;
void VirtualRefPtr_Assign(COUNTEDOBJ **ppobj, COUNTEDOBJ *pobj);
void func_00141D38(JT *, int);
void func_0018D698(LO *, GADGETSLOT *, LO *);
}
extern "C" void UseSlyGadget(SLY *psly, int gadget)
{
    B_002DEB30.gadget = gadget;
    bevy_camera_follow_activity(&B_002DEB30, 0x3C, psly);
    switch (gadget) {
    case 29: {
        SpendJtGadgetPower(psly, gadget);
        SetClockRate(&g_2dded0, 1, D_002BF3EC);
        B_003E1BEC = -1.0f;
        AMB *emitter = NewEmitter(0x67);
        SetEmitterUnpositioned(emitter, 0);
        VirtualRefPtr_Assign((COUNTEDOBJ **)&psly->pemitter, (COUNTEDOBJ *)emitter);
        return;
    }
    case 42: {
        SpendJtGadgetPower(psly, gadget);
        SetClockRate(&g_2dded0, 1, D_002BF3F0);
        B_003E1BEC = 0.7f;
        AMB *emitter = NewEmitter(0x66);
        SetEmitterUnpositioned(emitter, 0);
        VirtualRefPtr_Assign((COUNTEDOBJ **)&psly->pemitter, (COUNTEDOBJ *)emitter);
        return;
    }
    case 33:
        SpendJtGadgetPower(psly, gadget);
        SetJtState(psly, 9, -1);
        return;
    case 27:
        SpendJtGadgetPower(psly, gadget);
        SetJmpBodyState((JMP *)psly->PvJmp(), 0x13, 0);
        return;
    case 26:
    case 37:
    case 38:
    case 41: {
        GADGETSLOT *pslot = func_0018D6F8(psly, gadget);
        if (psly->field_0x11B4 >= 4 && psly->field_0x11B4 <= 6) {
            CarryThrow_SetState((CARRYTHROW *)psly->PvCarry(), CARRYTHROWS_Throw);
            return;
        }
        if (pslot->plo) {
            StartAttach((ATTACH *)psly->PvAttach(), 0xB, pslot->plo, 0);
            return;
        }
        GADGETOBJ *pgadget = (GADGETOBJ *)PloLeaseCloneObject((CLONEPOOL *)pslot->ppool, 0);
        if (pgadget == 0)
            return;
        pgadget->gadget = pslot->gadget;
        if (FGadgetObjKept((GADGETOBJ *)pgadget)) {
            pgadget->powner = psly;
            func_0018D698(psly, pslot, (LO *)pgadget);
        }
        psly->pgadgetLeased = (GADGETOBJ *)pgadget;
        GrfbtnJtGadget(psly, gadget);
        SetJtState(psly, 0x17, -1);
        CarryThrow_SetState((CARRYTHROW *)psly->PvCarry(), CARRYTHROWS_Aim);
        return;
    }
    case 34:
    case 35:
        psly->field_0x9BC = gadget;
        if (gadget == 35)
            psly->field_0x130C = psly->field_0x1FE0;
        else
            psly->field_0x130C = psly->field_0x1FE4;
        StartAttach((ATTACH *)psly->PvAttach(), 0xB, 0, 0);
        return;
    case 24:
        SpendJtGadgetPower(psly, gadget);
        SetJtState(psly, 6, -1);
        return;
    case 25:
        SpendJtGadgetPower(psly, gadget);
        SetJtState(psly, 0x18, 0xC);
        return;
    case 39:
        SpendJtGadgetPower(psly, gadget);
        SetJtState(psly, 5, 9);
        return;
    case 40:
        SpendJtGadgetPower(psly, gadget);
        StartAttach((ATTACH *)psly->PvAttach(), 2, 0, 0);
        return;
    case 31: {
        int expl = psly->field_0x204C;
        if (expl)
            SendEmptyMessage((EXPL *)expl);
        SpendJtGadgetPower(psly, gadget);
        SetJmpState((JMP *)psly->PvJmp(), 9, 0, 0);
        return;
    }
    case 30:
        SpendJtGadgetPower(psly, gadget);
        SetJmpState((JMP *)psly->PvJmp(), 0xE, 0, 0);
        return;
    default:
        func_00141D38(psly, gadget);
        return;
    }
}
