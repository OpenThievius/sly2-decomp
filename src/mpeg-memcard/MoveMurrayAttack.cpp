// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "murray.h"
#include "asega.h"
#include "joy.h"
extern "C" {
QW func_00204E38(MURRAY *, ASEGA *, float);
float *PeaFindAsegLabel(void *, int);
QW SetVectorCylind__FP6VECTORfff(float, float, float);
QW bevy_camera_follow_track_heading_weight(void *, void *, QW);
void func_002046F0(void *, void *);
extern float D_002C0A20[];
extern LM g_2bbb60;
}
static inline float GLimitLm(LM *plm, float g)
{
    float lo = plm->gMin;
    float hi = plm->gMax;
    if (g < lo)
        return lo;
    if (hi < g)
        return hi;
    return g;
}
extern "C" void MoveMurrayAttack(MURRAY *pmurray)
{
    ASEGA *pasega = (ASEGA *)pmurray->field_0x1030;
    if (pasega != 0) {
        QW velocity = func_00204E38(pmurray, pasega, pasega->tLocal);
        pmurray->velGoal = VectorScaleX(velocity, VectorHolderFromFloat(-1.0f).m_q);
        if (pmurray->field_0x1818 != 0) {
            ASEGA *pasegaNow = (ASEGA *)pmurray->field_0x1030;
            float *plabelStart = PeaFindAsegLabel(pasegaNow->paseg, 0x240);
            float *plabelEnd = PeaFindAsegLabel(((ASEGA *)pmurray->field_0x1030)->paseg, 0x242);
            float u = (((ASEGA *)pmurray->field_0x1030)->tLocal - *plabelStart) / (*plabelEnd - *plabelStart);
            float blend = GLimitLm(&g_2bbb60, D_002C0A20[0] + u * (D_002C0A20[1] + u * D_002C0A20[2]));
            JOY *pjoy = pmurray->pjoy;
            float distance = LaneX(SqrtX(SquaredLengthXy(*(QW *)((char *)pmurray + 0x1700))));
            QW cylinder = SetVectorCylind__FP6VECTORfff(pjoy->radStick, pjoy->uStick * distance, 0.0f);
            QW heading = bevy_camera_follow_track_heading_weight(0, pmurray, cylinder);
            QW scaledHeading = VectorScaleX(heading, VectorHolderFromFloat(-1.0f).m_q);
            pmurray->velGoal = BlendX(VectorHolderFromFloat(1.0f - blend).m_q, pmurray->velGoal, VectorHolderFromFloat(blend).m_q, scaledHeading);
        }
    }
    if (pmurray->field_0x10DC != 0) {
        if (pmurray->focusKind == 4)
            func_002046F0(pmurray, (void *)pmurray->field_0x10DC);
    }
}
