// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "murray.h"
#include "asega.h"
#include "joy.h"
extern "C" {
QW VelLoFromAsega(float t, void *plo, ASEGA *asega);
ASEGEVENT *PeaFindAsegLabel(ASEG *, int);
QW ComputePolarOffset(float, float, float);
struct LO;
QW bevy_camera_follow_track_heading_weight(LO *from, LO *to, QW vector);
void TurnStepToLo(void *, void *);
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
        QW velocity = VelLoFromAsega(pasega->tLocal, pmurray, pasega);
        pmurray->velGoal = VectorScaleX(velocity, VectorHolderFromFloat(-1.0f).m_q);
        if (pmurray->field_0x1818 != 0) {
            ASEGEVENT *plabelStart = PeaFindAsegLabel(((ASEGA *)pmurray->field_0x1030)->paseg, 0x240);
            ASEGEVENT *plabelEnd = PeaFindAsegLabel(((ASEGA *)pmurray->field_0x1030)->paseg, 0x242);
            float u = (((ASEGA *)pmurray->field_0x1030)->tLocal - plabelStart->tLocal) / (plabelEnd->tLocal - plabelStart->tLocal);
            float blend = GLimitLm(&g_2bbb60, D_002C0A20[0] + u * (D_002C0A20[1] + u * D_002C0A20[2]));
            JOY *pjoy = pmurray->pjoy;
            float distance = LaneX(SqrtX(SquaredLengthXy(*(QW *)(pmurray->blendFocus + 0x10))));
            QW velocityStick = ComputePolarOffset(pjoy->radStick, pjoy->uStick * distance, 0.0f);
            QW heading = bevy_camera_follow_track_heading_weight(0, pmurray, velocityStick);
            QW scaledHeading = VectorScaleX(heading, VectorHolderFromFloat(-1.0f).m_q);
            pmurray->velGoal = BlendX(VectorHolderFromFloat(1.0f - blend).m_q, pmurray->velGoal, VectorHolderFromFloat(blend).m_q, scaledHeading);
        }
    }
    if (pmurray->field_0x10DC != 0) {
        if (pmurray->focusKind == 4)
            TurnStepToLo(pmurray, (void *)pmurray->field_0x10DC);
    }
}
