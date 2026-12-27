// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "sw.h"
#include "lsg.h"
#include "vu0inline.h"
#include "vectorops.h"
#include "stackframe.h"

struct ALO;
extern "C" {
void *PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(int, QW, QW, int, ALO **, LSG *);
void bevy_camera_follow_push_out(SW *, QW, QW, int (*)(void *, void *), void *, int *, ALO ***);
int FFilterDprizeObjects(void *, void *);
extern SW B_003DD490;
extern QW g_2a2dc0;

// Finds a ground point at pos, among the given objects or those found along the line up from it. With pos inside a shape, the point is
// where the line up by dzUp leaves it; else it is the first surface down to dzDown (pos itself when dzDown is not negative). Fails when there
// is no such point, or its normal is below zNormalMin in z
int func_001C6DE8(QW pos, int cpalo, ALO **apalo, QW *pposOut, float dzDown, float dzUp, float zNormalMin)
{
    LSG lsg;
    CSTACKFRAME frame;
    int calo = cpalo;
    CStackFrame_Construct(&frame);
    VectorHolder endUp, endDown;
    endUp = PointAlongHolder(pos, g_2a2dc0, dzUp);
    endDown = PointAlongHolder(pos, g_2a2dc0, dzDown);
    if (apalo == 0) {
        bevy_camera_follow_push_out(&B_003DD490, pos, endUp.m_q, FFilterDprizeObjects, 0, &calo, (ALO ***)&apalo);
    }
    if (dzUp > 0.0f) {
        if (PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(0, pos, endUp.m_q, calo, apalo, &lsg) != 0 && lsg.as[0] == 0.0f) {
            if (lsg.as[1] == 1.0f || ((VECTOR *)&lsg.anormal[1])->z < zNormalMin) {
                CStackFrame_Destructor(&frame, 2);
                return 0;
            }
            *pposOut = lsg.apos[1];
            CStackFrame_Destructor(&frame, 2);
            return 1;
        }
    }
    if (dzDown < 0.0f) {
        if (PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(0, pos, endDown.m_q, calo, apalo, &lsg) != 0 && lsg.as[0] != 0.0f) {
            if (((VECTOR *)&lsg.anormal[0])->z < zNormalMin) {
                CStackFrame_Destructor(&frame, 2);
                return 0;
            }
            *pposOut = lsg.apos[0];
            CStackFrame_Destructor(&frame, 2);
            return 1;
        }
        CStackFrame_Destructor(&frame, 2);
        return 0;
    }
    *pposOut = pos;
    CStackFrame_Destructor(&frame, 2);
    return 1;
}
}
