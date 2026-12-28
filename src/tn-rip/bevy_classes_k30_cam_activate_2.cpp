// SPDX-License-Identifier: GPL-3.0-or-later
#include "cplcy.h"
#include "clock.h"
#include "sly2.h"
#ifndef __mips__
#include "sw.h"
extern SW B_003DD490;
#endif
struct AMB;
extern "C" void SetEmitterUnpositioned(AMB *pamb, LO *palo);
extern "C" {
#ifdef __mips__
extern float g_3e1be0;
#else
#define g_3e1be0 (*(float *)&B_003DD490.field_0x4750)
#endif
void ActivateCplcy(K30CAM *, void *, void *);
struct AMB;
AMB *NewEmitter(s32 sfxid);
void VirtualRefPtr_Assign(void **, void *);
void PauseAmb(void *);
void SetCmNearClip(CM *, float);
void bevy_classes_k30_cam_150ef0(K30CAM *);
void DecomposeRotateMatrixPanTilt__FP7MATRIX3PfT1(MATRIX3 *pmat, float *ppan, float *ptilt);

void bevy_classes_k30_cam_activate_2(K30CAM *pcpz, void *pso, void *pv)
{
    ActivateCplcy(pcpz, pso, pv);
    void *pambZoom = NewEmitter(0x26);
    SetEmitterUnpositioned((AMB *)pambZoom, 0);
    VirtualRefPtr_Assign(&pcpz->field_0xC0, pambZoom);
    void *pambBinoc = NewEmitter(0x25);
    SetEmitterUnpositioned((AMB *)pambBinoc, 0);
    VirtualRefPtr_Assign(&pcpz->field_0xC4, pambBinoc);
    PauseAmb(pcpz->field_0xC0);
    CM *camera = &B_002DDF40;
    DecomposeRotateMatrixPanTilt__FP7MATRIX3PfT1((MATRIX3 *)&camera->mat, &pcpz->radPan, &pcpz->radTilt);
    pcpz->radTilt = 0;
    pcpz->distance = 0;
    pcpz->rate = 0;
    pcpz->fovMin = camera->radFovTarget / pcpz->field_0xB4;
    pcpz->fovMax = camera->radFovTarget;
    SetCmNearClip(camera, 49.0f);
    bevy_classes_k30_cam_150ef0(pcpz);
    camera->cplook.cActivate += 1;
    g_3e1be0 = g_2dded0.t;
}
}
