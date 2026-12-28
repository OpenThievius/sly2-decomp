// SPDX-License-Identifier: GPL-3.0-or-later
#include "dl.h"
#include "guard.h"
#include "attach.h"
#include "stepguard.h"
#include "vu0inline.h"
#include "ps2inline.h"
#include "cstackframe.h"
#ifndef __mips__
#include "sw.h"
#include "types.h"
extern "C" SW g_sw;
#endif

extern "C" {
struct LSG;
struct GEOM;
SENSORENTRY *PentryFindSensorLo(SENSOR *psensor, LO *plo);
struct LO;
s128 PosLoWorld(LO *plo);
void SetSensorEntryState(SENSOR *psensor, SENSORENTRY *pentry, int state);
void bevy_camera_follow_push_out(SW *psw, QW, QW, void *pfnFilter, STEPGUARD *pguard, int *pcount, GEOM ***papgeom);
SO *PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(int grf, QW start, QW end, int cpso, SO **apso, LSG *plsg);
extern SW g_sw; /* the world */
extern char FFilterSensorSight[];
extern float g_2bf638;
#ifdef __mips__
extern DL g_sw_dlStepguard; /* the world list of guards */
#else
#define g_sw_dlStepguard (g_sw.dlStepguard)
#endif
}

/* Has each guard that senses the player forget him when he is out of range or something is in the way. */
extern "C" void ForgetJtGuards(ATTACH *pattach)
{
    CListWalk walk(&g_sw_dlStepguard);
    QW posGuard;
    QW posTarget;
    for (STEPGUARD *pguard = (STEPGUARD *)g_sw_dlStepguard.head; pguard != 0; pguard = pguard->pnext) {
        SENSORENTRY *pentry = PentryFindSensorLo(pguard->psensor, pattach->pjt);
        if (pentry != 0 && pentry->state != 0 && (pguard->psensor->grfSensing & 1) == 0) {
            posGuard = PosLoWorld(pguard);
            posTarget = PosLoWorld(pattach->pjt);
            float distance = LaneX(SqrtX(SquaredLength(VectorSub(posGuard, posTarget))));
            int fOutOfRange = g_2bf638 < distance;
            if (fOutOfRange) {
                SetSensorEntryState(pguard->psensor, pentry, 0);
            } else {
                CStackFrame frame;
                int cgeom;
                GEOM **apgeom;
                bevy_camera_follow_push_out(&g_sw, posGuard, posTarget, FFilterSensorSight, pguard, &cgeom, &apgeom);
                if (PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(0, posGuard, posTarget, cgeom, (SO **)apgeom, 0) == 0)
                    continue;
                SetSensorEntryState(pguard->psensor, pentry, 0);
            }
        }
    }
}
