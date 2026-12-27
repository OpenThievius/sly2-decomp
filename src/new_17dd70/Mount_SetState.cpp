// SPDX-License-Identifier: GPL-3.0-or-later
#include "mount.h"
#include "sly2.h"
#include "xf.h"
#include "blot.h"
#include "amb.h"
extern "C" {
extern char B_002DEB30;
extern QW g_2a2dd0;
MATRIX4 ConvertXfMatrix4(XF *, XF *, void *);
QW DecomposeRotateMatrixEuler(void *);
void Mount_UpdateHealthBlot(MOUNT *);
AMB *NewEmitter(int);
void PauseAmb(AMB *);
void SetEmitterUnpositioned(AMB *, LO *);
void SetSmaGoal__FP3SMA3OID(void *, int);
void SetSoCnstrForce(MOUNT *, int);
void SetSoCnstrTorque(MOUNT *, int);
void SetXfKind(MOUNT *, XF *, int);
void StopAmb(AMB *, float);
void VirtualRefPtr_Assign(AMB **, AMB *);
extern "C" void bevy_camera_follow_activity(void *, int, MOUNT *);
int func_0012DC18(MOUNT *, XF *, int, int, int, QW);
void func_0012E460(int *);
void func_0017F4C0(MOUNT *, ANIMENTRY *);
void func_001A58D0(MOUNT *, int, int);
void func_001F68A8(MOUNT *, int);
void PlayBlotSpriteLabel(BLOT *, int);
}

extern "C" void Mount_SetState(MOUNT *mount, int newState)
{
    int stateOld = mount->state;
    if (newState == stateOld)
        return;
    switch (stateOld) {
    case -1: {
        BLOT *pblot = (BLOT *)mount->pblot;
        if (pblot != 0) {
            pblot->Select(-1);
            PlayBlotSpriteLabel((BLOT *)mount->pblot, 0x34F);
            Mount_UpdateHealthBlot(mount);
            if (mount->field_0x2A8 != -1) {
                AMB *pamb = NewEmitter(mount->field_0x2A8);
                SetEmitterUnpositioned(pamb, 0);
                VirtualRefPtr_Assign(&mount->pamb, pamb);
                PauseAmb(mount->pamb);
            }
        }
        break;
    }
    case 3:
        func_0012E460(&mount->hActA);
        func_0012E460(&mount->hActB);
        SetXfKind(mount, mount->pxfLinear, 2);
        SetXfKind(mount, mount->pxfAngular, 2);
        func_001A58D0(mount, 0, 0xF);
        SetSoCnstrForce(mount, 5);
        SetSoCnstrTorque(mount, 4);
        func_001F68A8(mount, 0);
        mount->ploAttach = 0;
        break;
    case 1: {
        for (int irec = 0; irec < mount->crec; irec++) {
            if (mount->arec[irec].psma != 0)
                SetSmaGoal__FP3SMA3OID(mount->arec[irec].psma, 0x66);
        }
        break;
    }
    }
    mount->state = newState;
    mount->tState = g_2dded0.t;
    switch (newState) {
    case -1: {
        BLOT *pblot = (BLOT *)mount->pblot;
        if (pblot != 0)
            pblot->Hide();
        AMB **ppamb = &mount->pamb;
        if (*ppamb != 0) {
            StopAmb(*ppamb, 0.0f);
            VirtualRefPtr_Assign(ppamb, 0);
        }
        break;
    }
    case 3: {
        MATRIX4 world;
        void *handle = mount->ploAttach->Slot32(&world);
        MATRIX4 matrix = ConvertXfMatrix4(mount->axf->pxfParent, mount->pxfLinear->pxfParent, &world);
        world = matrix;
        mount->SetParent(mount->ploAttach->psoParent, handle, 3);
        mount->Slot35(g_2a2dd0);
        mount->Slot36(g_2a2dd0);
        mount->hActA = func_0012DC18(mount, mount->pxfLinear, 1, 7, 2, *(QW *)&world.mat[3][0]);
        QW euler = DecomposeRotateMatrixEuler(&world);
        mount->hActB = func_0012DC18(mount, mount->pxfAngular, 1, 7, 2, euler);
        SetSoCnstrForce(mount, 1);
        SetSoCnstrTorque(mount, 1);
        func_001F68A8(mount, 1);
        break;
    }
    case 4:
        bevy_camera_follow_activity(&B_002DEB30, 0x10, mount);
        break;
    }
    func_0017F4C0(mount, newState != -1 ? &mount->aentry[newState] : 0);
}
