// SPDX-License-Identifier: GPL-3.0-or-later
#include "mount.h"
#include "sly2.h"
#include "xf.h"
#include "blot.h"
#include "amb.h"
struct SMA;
extern "C" void SetEmitterUnpositioned(AMB *pamb, LO *palo);
extern "C" void SetXfKind(SO *pso, XF *pxf, int kind);
extern "C" {
extern char B_002DEB30;
extern QW g_2a2dd0;
MATRIX4 ConvertXfMatrix4(XF *, XF *, void *);
QW DecomposeRotateMatrixEuler(void *);
void Mount_UpdateHealthBlot(MOUNT *);
AMB *NewEmitter(int);
void PauseAmb(AMB *);
void SetSmaGoal__FP3SMA3OID(SMA *psma, int oid);
struct SO;
void SetSoCnstrForce(SO *pso, int cnstr);
struct SO;
void SetSoCnstrTorque(SO *pso, int cnstr);
void StopAmb(AMB *, float);
void VirtualRefPtr_Assign(AMB **, AMB *);
extern "C" void bevy_camera_follow_activity(void *mgr, int event, void *arg);
int func_0012DC18(MOUNT *, XF *, int, int, int, QW);
void func_0012E460(int *);
struct SOHIT;
struct ANIMENTRY;
void func_0017F4C0(SOHIT *psohit, ANIMENTRY *pentry);
struct LO;
void func_001A58D0(LO *plo, LO *ploParent, int grf);
struct SO;
void func_001F68A8(SO *pso, int value);
void PlayBlotSpriteLabel(BLOT *, int);
}

extern "C" void Mount_SetState(MOUNT *pmount, int newState)
{
    int stateOld = pmount->state;
    if (newState == stateOld)
        return;
    switch (stateOld) {
    case -1: {
        BLOT *pblot = (BLOT *)pmount->pblot;
        if (pblot != 0) {
            pblot->Select(-1);
            PlayBlotSpriteLabel((BLOT *)pmount->pblot, 0x34F);
            Mount_UpdateHealthBlot(pmount);
            if (pmount->field_0x2A8 != -1) {
                AMB *pamb = NewEmitter(pmount->field_0x2A8);
                SetEmitterUnpositioned(pamb, 0);
                VirtualRefPtr_Assign(&pmount->pamb, pamb);
                PauseAmb(pmount->pamb);
            }
        }
        break;
    }
    case 3:
        func_0012E460(&pmount->hActA);
        func_0012E460(&pmount->hActB);
        SetXfKind(pmount, pmount->pxfLinear, 2);
        SetXfKind(pmount, pmount->pxfAngular, 2);
        func_001A58D0(pmount, 0, 0xF);
        SetSoCnstrForce(pmount, 5);
        SetSoCnstrTorque(pmount, 4);
        func_001F68A8(pmount, 0);
        pmount->ploAttach = 0;
        break;
    case 1: {
        for (int irec = 0; irec < pmount->crec; irec++) {
            if (pmount->arec[irec].psma != 0)
                SetSmaGoal__FP3SMA3OID((SMA *)pmount->arec[irec].psma, 0x66);
        }
        break;
    }
    }
    pmount->state = newState;
    pmount->tState = g_2dded0.t;
    switch (newState) {
    case -1: {
        BLOT *pblot = (BLOT *)pmount->pblot;
        if (pblot != 0)
            pblot->Hide();
        AMB **ppamb = &pmount->pamb;
        if (*ppamb != 0) {
            StopAmb(*ppamb, 0.0f);
            VirtualRefPtr_Assign(ppamb, 0);
        }
        break;
    }
    case 3: {
        MATRIX4 world;
        void *handle = pmount->ploAttach->Slot32(&world);
        MATRIX4 matrix = ConvertXfMatrix4(pmount->axf->pxfParent, pmount->pxfLinear->pxfParent, &world);
        world = matrix;
        pmount->SetParent(pmount->ploAttach->psoParent, handle, 3);
        pmount->Slot35(g_2a2dd0);
        pmount->Slot36(g_2a2dd0);
        pmount->hActA = func_0012DC18(pmount, pmount->pxfLinear, 1, 7, 2, *(QW *)&world.mat[3][0]);
        QW euler = DecomposeRotateMatrixEuler(&world);
        pmount->hActB = func_0012DC18(pmount, pmount->pxfAngular, 1, 7, 2, euler);
        SetSoCnstrForce(pmount, 1);
        SetSoCnstrTorque(pmount, 1);
        func_001F68A8(pmount, 1);
        break;
    }
    case 4:
        bevy_camera_follow_activity(&B_002DEB30, 0x10, pmount);
        break;
    }
    func_0017F4C0(pmount, newState != -1 ? &pmount->aentry[newState] : 0);
}
