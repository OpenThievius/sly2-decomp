#ifndef __mips__
#include <math.h> /* host: fabsf is a builtin of retail's compiler */
#endif
#include "sly2.h"
#include "gamesave.h"
#include "cref.h"
#include "cplcy.h"
#include "amb.h"
#include "joy.h"
#include "clq.h"
#include "lm.h"
#include "sw.h"
#include "clock.h"
#include "cm.h"
#include "gmath.h"
float GLimitAbs(float value, float limit);
float GLimitLm(LM *range, float value);
struct SMP;
extern "C" {
void UpdateCplcy(struct CPLCY *pcplcy, struct CPDEFI *pcpdefi, struct JOY *pjoy);


float GSmooth__FfffP3SMPPf(float, float, float, SMP *, float *);
void SetAmbPitch(AMB *, float);
void SetAmbVolume(AMB *, float);
void ContinueAmb(AMB *);
void PauseAmb(AMB *);
void SetCmFov(CM *, float);
void SetCmLookAt(CM *, QW, QW, float, float);
QW PosCplookEye(CPLOOK *);
struct SAVEPATH;
struct SAVEDATA;
void CRef_Destruct(CRef *);
float RadNormalize__Ff(float);
extern CLQ D_002BD980;
extern float D_002BD990;
extern float D_002BD994;
extern float g_dradCplookPanRate;
extern float g_dradCplookTiltRate;
extern float D_002BD9B0[2];
extern LM D_002BBB68;
extern LM g_2bbb60;
extern SMP g_smpCplookPan;
extern SW g_sw;
}

extern "C" void UpdateCplook(CPLOOK *pcplook, CPDEFI *pv, JOY *pjoy)
{
    UpdateCplcy(pcplook, pv, pjoy);
    float u = pcplook->u;
    float yZoom = pjoy->yStickRight;
    float du = (D_002BD980.g0 + u * (D_002BD980.g1 + u * D_002BD980.g2)) * yZoom * fabsf(yZoom);
    pcplook->du = du;
    u = u + du * g_2dded0.dt;
    u = GLimit(u, 0.0f, 1.0f);
    pcplook->u = u;
    if (pcplook->du != 0.0f && 0.0f < u && u < 1.0f) {
        AMB *pamb = (AMB *)pcplook->ambience;
        SetAmbPitch(pamb, GLimitLm(&D_002BBB68, fabsf(pcplook->du)));
        pamb = (AMB *)pcplook->ambience;
        SetAmbVolume(pamb, GLimitLm(&g_2bbb60, fabsf(pcplook->du) * 0.5f + 0.5f));
        if (((AMB *)pcplook->ambience)->cPause > 0)
            ContinueAmb((AMB *)pcplook->ambience);
    } else if (((AMB *)pcplook->ambience)->cPause <= 0) {
        PauseAmb((AMB *)pcplook->ambience);
    }
    float t = 1.0f - pcplook->u;
    SetCmFov(&g_cm, (1.0f - t) * pcplook->fovMin + t * pcplook->fovMax);
    float x = pjoy->xStick;
    float y = pjoy->yStick;
    float dradPan = -fabsf(x) * x * D_002BD990;
    float dradTilt = -fabsf(y) * y * D_002BD994;
    int fInvert = RefGetGameSaveValue(g_sw.psavepathReverseLookAround, &g_savedata).m_tag.m_n;
    if (fInvert)
        dradTilt = -dradTilt;
    dradPan = pcplook->dradPan + GLimitAbs(dradPan - pcplook->dradPan, g_dradCplookPanRate * g_2dded0.dt);
    dradTilt = pcplook->dradTilt + GLimitAbs(dradTilt - pcplook->dradTilt, g_dradCplookTiltRate * g_2dded0.dt);
    float dtHalf = g_2dded0.dt * 0.5f;
    float radMin;
    float radMax;
    GSmooth__FfffP3SMPPf(pcplook->radPan, pcplook->radPanMin, dtHalf, &g_smpCplookPan, &radMin);
    GSmooth__FfffP3SMPPf(pcplook->radPan, pcplook->radPanMax, dtHalf, &g_smpCplookPan, &radMax);
    pcplook->dradPan = GLimit(dradPan, radMin, radMax);
    GSmooth__FfffP3SMPPf(pcplook->radTilt, pcplook->radTiltMin, dtHalf, &g_smpCplookPan, &radMin);
    GSmooth__FfffP3SMPPf(pcplook->radTilt, pcplook->radTiltMax, dtHalf, &g_smpCplookPan, &radMax);
    pcplook->dradTilt = GLimit(dradTilt, radMin, radMax);
    float rFov = g_cm.radFov;
    float turnRate = (1.0f - rFov) * D_002BD9B0[0] + rFov * D_002BD9B0[1];
    pcplook->radPan = pcplook->radPan + turnRate * pcplook->dradPan * g_2dded0.dt;
    pcplook->radTilt = pcplook->radTilt + turnRate * pcplook->dradTilt * g_2dded0.dt;
    if (pcplook->radPanMax - pcplook->radPanMin >= 2.0f * 3.14159274f)
        pcplook->radPan = RadNormalize__Ff(pcplook->radPan);
    QW posEye = PosCplookEye(pcplook);
    SetCmLookAt(&g_cm, posEye, PosCplookAnchor(pcplook), 0.0f, 0.0f);
    g_sw.field_0x4750 = g_2dded0.t;
}
