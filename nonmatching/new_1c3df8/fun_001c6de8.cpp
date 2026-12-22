// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "sw.h"
#include "lsg.h"
#include "vu0inline.h"

struct ALO;
struct CSTACKFRAME { u8 unknown_0x0[0x10]; };
extern "C" {
void *CStackFrame_Construct(CSTACKFRAME *);
void CStackFrame_Destructor(CSTACKFRAME *, int);
void *PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(int, QW, QW, int, ALO **, LSG *);
void bevy_camera_follow_push_out(SW *, QW, QW, int (*)(void *, void *), void *, int *, ALO ***);
int FFilterDprizeObjects(void *, void *);
extern SW B_003DD490;
extern QW g_2a2dc0;

int func_001C6DE8(QW pos, int count, ALO **apalo, QW *pposOut, float scaleA, float scaleB, float limit)
{
    LSG lsg;
    CSTACKFRAME frame;
    int calo = count;
    CStackFrame_Construct(&frame);
    VectorHolder endA;
    endA.m_q = ScaleAddX(pos, g_2a2dc0, VectorHolderFromFloat(scaleB).m_q);
    VectorHolder endB;
    endB.m_q = ScaleAddX(pos, g_2a2dc0, VectorHolderFromFloat(scaleA).m_q);
    if (apalo == 0) {
        bevy_camera_follow_push_out(&B_003DD490, pos, endA.m_q, FFilterDprizeObjects, 0, &calo, (ALO ***)&apalo);
    }
    if (scaleB > 0.0f) {
        if (PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(0, pos, endA.m_q, calo, apalo, &lsg) != 0 && lsg.as[0] == 0.0f) {
            if (lsg.as[1] == 1.0f || ((VECTOR *)&lsg.anormal[1])->z < limit) {
                CStackFrame_Destructor(&frame, 2);
                return 0;
            }
            *pposOut = lsg.apos[1];
            CStackFrame_Destructor(&frame, 2);
            return 1;
        }
    }
    if (scaleA < 0.0f) {
        if (PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(0, pos, endB.m_q, calo, apalo, &lsg) != 0 && lsg.as[0] != 0.0f) {
            if (((VECTOR *)&lsg.anormal[0])->z < limit) {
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
