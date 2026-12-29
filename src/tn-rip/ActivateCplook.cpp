#include "sly2.h"
#include "cplcy.h"
#include "clock.h"
#include "jt.h"
#include "lm.h"
#ifndef __mips__
#include "sw.h"
extern SW g_sw;
#endif
extern "C" void SetEmitterUnpositioned(AMB *pamb, LO *palo);
extern "C" {
extern const LM g_lmCplookPan, g_lmCplookTilt, D_002BD968, D_002BD970;
extern LM g_lmCplookTiltClamp;
#ifdef __mips__
extern float B_FLT_003E1BE0;
#else
#define B_FLT_003E1BE0 (*(float *)&g_sw.field_0x4750)
#endif
void ActivateCplcy(CPLCY *self, SO *fActive, void *pv);
struct AMB;
AMB *NewEmitter(s32 sfxid);
struct COUNTEDOBJ;
void VirtualRefPtr_Assign(COUNTEDOBJ **ppobj, COUNTEDOBJ *pobj);
void PauseAmb(AMB *pamb);
void DecomposeRotateMatrixPanTilt__FP7MATRIX3PfT1(MATRIX3 *mat, float *pan, float *tilt);
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
MATRIX4 *PmatLoWorld(LO *plo);
float GLimitLm__FP2LMf(LM *, float);
void SetCmNearClip(CM *pcm, f32 sNearClip);
}
extern "C" void ActivateCplook(CPLOOK *pcplook, SO *pso, void *pv)
{
    ActivateCplcy(pcplook, pso, pv);
    AMB *pambZoom = NewEmitter(0x26);
    SetEmitterUnpositioned(pambZoom, 0);
    VirtualRefPtr_Assign((COUNTEDOBJ **)&pcplook->ambience, (COUNTEDOBJ *)pambZoom);
    AMB *pambBinoc = NewEmitter(0x25);
    SetEmitterUnpositioned(pambBinoc, 0);
    VirtualRefPtr_Assign((COUNTEDOBJ **)&pcplook->field_0x38, (COUNTEDOBJ *)pambBinoc);
    PauseAmb((AMB *)pcplook->ambience);
    CM *pcmView = &g_cm;
    DecomposeRotateMatrixPanTilt__FP7MATRIX3PfT1((MATRIX3 *)&pcmView->mat, &pcplook->radPan, &pcplook->radTilt);
    if (FIsBasicDerivedFrom((BASIC *)pcplook->active, CID_JT)) {
        *(LM *)&pcplook->radPanMin = g_lmCplookPan;
        *(LM *)&pcplook->radTiltMin = g_lmCplookTilt;
    } else {
        *(LM *)&pcplook->radPanMin = D_002BD968;
        *(LM *)&pcplook->radTiltMin = D_002BD970;
        pcplook->radPanSaved = pcplook->radPan;
        pcplook->radTiltSaved = pcplook->radTilt;
        MATRIX4 *pmatFocus = PmatLoWorld((LO *)pcplook->active);
        DecomposeRotateMatrixPanTilt__FP7MATRIX3PfT1((MATRIX3 *)pmatFocus, &pcplook->radPan, &pcplook->radTilt);
        float radTilt = GLimitLm__FP2LMf(&g_lmCplookTiltClamp, pcplook->radTilt);
        pcplook->radTilt = radTilt;
        pcplook->radPanMin += pcplook->radPan;
        pcplook->radPanMax += pcplook->radPan;
        pcplook->radTiltMin += radTilt;
        pcplook->radTiltMax += radTilt;
        pcplook->radTiltMin = GLimitLm__FP2LMf(&g_lmCplookTiltClamp, radTilt);
        pcplook->radTiltMax = GLimitLm__FP2LMf(&g_lmCplookTiltClamp, pcplook->radTilt);
    }
    CM *pcm = &g_cm;
    pcplook->dradPan = 0;
    pcplook->dradTilt = 0;
    pcplook->u = 0;
    pcplook->du = 0;
    pcplook->fovMin = pcm->radFovTarget / pcplook->field_0x28;
    pcplook->fovMax = pcm->radFovTarget;
    SetCmNearClip(pcm, 49.0f);
    pcplook->cActivate += 1;
    B_FLT_003E1BE0 = g_2dded0.t;
}
