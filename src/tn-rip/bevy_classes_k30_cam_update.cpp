// SPDX-License-Identifier: GPL-3.0-or-later
#include "cplcy.h"
#include "amb.h"
#include "sly2.h"
#include "smp.h"
#include "matrix3q.h"
#include "util_api.h"
#include "clock.h"
#include "lm.h"
#include "cm.h"
#ifndef __mips__
#include <math.h> /* host: fabsf is a builtin of retail's compiler */
#endif
#ifndef __mips__
#include "sw.h"
extern SW g_sw;
#endif
static inline float Ratio(float value, float low, float high) {
    if (low == high) return 0.0f;
    return (value - low) / (high - low);
}
static inline float Clamp(float value, float low, float high) {
    if (value < low) return low;
    if (high < value) return high;
    return value;
}
extern "C" {
void ContinueAmb(AMB *);
QW DecomposeRotateMatrixEuler(MATRIX3 *pmat);
void DecomposeRotateMatrixPanTilt__FP7MATRIX3PfT1(MATRIX3 *mat, float *pan, float *tilt);
float GLimitLm__FP2LMf(LM *, float);
float GSmooth__FfffP3SMPPf(float, float, float, SMP *, float *);
void LoadRotateMatrixEuler__FP6VECTORP7MATRIX3(MATRIX3Q *, QW);
void PauseAmb(AMB *);
QW ApproachPointWithRamp(float dt, QW current, QW goal, SMP *smoothing, QW *velocityOut);
void SetAmbPitch(AMB *, float);
void SetAmbVolume(AMB *, float);
void SetCmFov(CM *, float);
void SetCmLookAt(CM *, QW, QW, float, float);
void SmoothMatrix(float, MATRIX3Q *, MATRIX3Q *, SMP *, MATRIX3Q *, QW *);
void UpdateCplcy(struct CPLCY *pcplcy, struct CPDEFI *pcpdefi, struct JOY *pjoy);
QW *__as__6VECTORG9VU_VECTOR(QW *self, QW value);
#ifdef __mips__
extern float B_003E1BE0;
#else
#define B_003E1BE0 (*(float *)&g_sw.field_0x4750)
#endif
extern LM D_002BBB68;
extern SMP D_002BD9B8, D_002BD9C8, D_002BD9D8, D_002BD9E8, D_002BD9F8;
extern LM g_2bbb60;
void bevy_classes_k30_cam_update(K30CAM *pcpz, CPDEFI *pcpdefi, JOY *pjoy) {
    MATRIX3Q prev;
    MATRIX3Q next;
    MATRIX3Q out;
    MATRIX3Q tmp;
    MATRIX4 placed;
    UpdateCplcy(pcpz, pcpdefi, pjoy);
    if (g_2dded0.dt != 0.0f) {
        if (pcpz->minDistance >= 0.0f) {
            float smoothed = GSmooth__FfffP3SMPPf(pcpz->distance, pcpz->minDistance, g_2dded0.dt, &D_002BD9B8, 0);
            float clamped = Clamp(smoothed, 0.0f, 1.0f);
            float delta = clamped - pcpz->distance;
            pcpz->rate = delta / g_2dded0.dt;
            pcpz->distance = clamped;
        }
        float rate = pcpz->rate;
        if (rate != 0.0f) {
            AMB *pamb = (AMB *)pcpz->field_0xC0;
            SetAmbPitch(pamb, GLimitLm__FP2LMf(&D_002BBB68, fabsf(rate)));
            pamb = (AMB *)pcpz->field_0xC0;
            SetAmbVolume(pamb, GLimitLm__FP2LMf(&g_2bbb60, fabsf(pcpz->rate) * 0.5f + 0.5f));
            if (((AMB *)pcpz->field_0xC0)->cPause > 0)
                ContinueAmb((AMB *)pcpz->field_0xC0);
        } else if (((AMB *)pcpz->field_0xC0)->cPause <= 0) {
            PauseAmb((AMB *)pcpz->field_0xC0);
        }
        if (pcpz->active != 0) {
            pcpz->previousPosition = ApproachPointWithRamp(g_2dded0.dt, pcpz->previousPosition, pcpz->currentPosition, &D_002BD9C8, 0);
            LoadRotateMatrixEuler__FP6VECTORP7MATRIX3(&tmp, pcpz->previousTarget);
            prev = tmp;
            LoadRotateMatrixEuler__FP6VECTORP7MATRIX3(&tmp, pcpz->currentTarget);
            next = tmp;
            SmoothMatrix(g_2dded0.dt, &prev, &next, &D_002BD9D8, &out, 0);
            pcpz->previousTarget = DecomposeRotateMatrixEuler((MATRIX3 *)&out);
            pcpz->previousDistance = RadSmooth__FfffP3SMPPf(pcpz->previousDistance, pcpz->currentDistance, g_2dded0.dt, &D_002BD9E8, 0);
            __as__6VECTORG9VU_VECTOR(&placed.row[3], pcpz->previousPosition);
            MATRIX4 *pmat = &placed;
            *(MATRIX3Q *)pmat = out;
            placed.mat[2][3] = 0.0f;
            placed.mat[1][3] = 0.0f;
            placed.mat[0][3] = 0.0f;
            pmat->mat[3][3] = 1.0f;
            SetCmPosMat(&g_cm, pmat);
            SetCmFov(&g_cm, pcpz->previousDistance);
            DecomposeRotateMatrixPanTilt__FP7MATRIX3PfT1((MATRIX3 *)&placed, &pcpz->radPan, &pcpz->radTilt);
            pcpz->distance = GLimitLm__FP2LMf(&g_2bbb60, Ratio(pcpz->previousDistance, pcpz->fovMin, pcpz->fovMax));
        } else {
            float t = 1.0f - pcpz->distance;
            SetCmFov(&g_cm, (1.0f - t) * pcpz->fovMin + t * pcpz->fovMax);
            QW targetOld = pcpz->target;
            QW targetGoal = bevy_classes_k30_cam_1507f8(pcpz);
            pcpz->target = ApproachPointWithRamp(g_2dded0.dt, targetOld, targetGoal, &D_002BD9F8, 0);
            QW positionOld = pcpz->position;
            QW positionGoal = bevy_classes_k30_cam_150780(pcpz);
            QW position = ApproachPointWithRamp(g_2dded0.dt, positionOld, positionGoal, &D_002BD9F8, 0);
            pcpz->position = position;
            SetCmLookAt(&g_cm, pcpz->target, position, 0.0f, 0.0f);
        }
        B_003E1BE0 = g_2dded0.t;
    }
}
}
