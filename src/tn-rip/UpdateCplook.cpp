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
struct SMP;
extern "C" {
void UpdateCplcy(CPLOOK *, void *, JOY *);
float GLimitLm__FP2LMf(LM *, float);
float GLimitAbs__Fff(float, float);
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
CRef RefGetGameSaveValue(SAVEPATH *path, SAVEDATA *data);
void CRef_Destruct(CRef *);
float RadNormalize__Ff(float);
extern CLQ D_002BD980;
extern float D_002BD990;
extern float D_002BD994;
extern float D_002BD998;
extern float D_002BD99C;
extern float D_002BD9B0[2];
extern LM D_002BBB68;
extern LM g_2bbb60;
extern SMP D_002BD9A0;
extern SW B_003DD490;
}

static inline float Clamp(float value, float low, float high)
{
    if (value < low)
        return low;
    if (high < value)
        return high;
    return value;
}

extern "C" void UpdateCplook(CPLOOK *pcplook, void *pv, JOY *pjoy)
{
    UpdateCplcy(pcplook, pv, pjoy);
    float u = pcplook->u;
    float yZoom = pjoy->yStickRight;
    float du = (D_002BD980.g0 + u * (D_002BD980.g1 + u * D_002BD980.g2)) * yZoom * fabsf(yZoom);
    pcplook->du = du;
    u = u + du * g_2dded0.dt;
    u = Clamp(u, 0.0f, 1.0f);
    pcplook->u = u;
    if (pcplook->du != 0.0f && 0.0f < u && u < 1.0f) {
        AMB *pamb = (AMB *)pcplook->ambience;
        SetAmbPitch(pamb, GLimitLm__FP2LMf(&D_002BBB68, fabsf(pcplook->du)));
        pamb = (AMB *)pcplook->ambience;
        SetAmbVolume(pamb, GLimitLm__FP2LMf(&g_2bbb60, fabsf(pcplook->du) * 0.5f + 0.5f));
        if (((AMB *)pcplook->ambience)->cPause > 0)
            ContinueAmb((AMB *)pcplook->ambience);
    } else if (((AMB *)pcplook->ambience)->cPause <= 0) {
        PauseAmb((AMB *)pcplook->ambience);
    }
    float t = 1.0f - pcplook->u;
    SetCmFov(&B_002DDF40, (1.0f - t) * pcplook->fovMin + t * pcplook->fovMax);
    float x = pjoy->xStick;
    float y = pjoy->yStick;
    float dradPan = -fabsf(x) * x * D_002BD990;
    float dradTilt = -fabsf(y) * y * D_002BD994;
    int fInvert = RefGetGameSaveValue(B_003DD490.psavepathReverseLookAround, &B_003D4A60).m_tag.m_n;
    if (fInvert)
        dradTilt = -dradTilt;
    dradPan = pcplook->dradPan + GLimitAbs__Fff(dradPan - pcplook->dradPan, D_002BD998 * g_2dded0.dt);
    dradTilt = pcplook->dradTilt + GLimitAbs__Fff(dradTilt - pcplook->dradTilt, D_002BD99C * g_2dded0.dt);
    float dtHalf = g_2dded0.dt * 0.5f;
    float radMin;
    float radMax;
    GSmooth__FfffP3SMPPf(pcplook->radPan, pcplook->radPanMin, dtHalf, &D_002BD9A0, &radMin);
    GSmooth__FfffP3SMPPf(pcplook->radPan, pcplook->radPanMax, dtHalf, &D_002BD9A0, &radMax);
    pcplook->dradPan = Clamp(dradPan, radMin, radMax);
    GSmooth__FfffP3SMPPf(pcplook->radTilt, pcplook->radTiltMin, dtHalf, &D_002BD9A0, &radMin);
    GSmooth__FfffP3SMPPf(pcplook->radTilt, pcplook->radTiltMax, dtHalf, &D_002BD9A0, &radMax);
    pcplook->dradTilt = Clamp(dradTilt, radMin, radMax);
    float rFov = B_002DDF40.radFov;
    float turnRate = (1.0f - rFov) * D_002BD9B0[0] + rFov * D_002BD9B0[1];
    pcplook->radPan = pcplook->radPan + turnRate * pcplook->dradPan * g_2dded0.dt;
    pcplook->radTilt = pcplook->radTilt + turnRate * pcplook->dradTilt * g_2dded0.dt;
    if (pcplook->radPanMax - pcplook->radPanMin >= 2.0f * 3.14159274f)
        pcplook->radPan = RadNormalize__Ff(pcplook->radPan);
    QW posEye = PosCplookEye(pcplook);
    SetCmLookAt(&B_002DDF40, posEye, PosCplookAnchor(pcplook), 0.0f, 0.0f);
    B_003DD490.field_0x4750 = g_2dded0.t;
}
