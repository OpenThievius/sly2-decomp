// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "lsg.h"
#include "vu0inline.h"
struct GEOM;
struct CSTACKFRAME { u8 unknown_0x0[0x10]; };
extern "C" {
extern float g_2be750;
extern float g_2be754;
extern QW g_2a2dc0;
void *CStackFrame_Construct(CSTACKFRAME *);
void CStackFrame_Destructor(CSTACKFRAME *, int);
void func_001B44D8(int *, GEOM ***);
void *PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(int, QW, QW, int, GEOM **, LSG *);
}

/* Tests the segment along the up vector g_2a2dc0 from *ppos + g_2be750 to *ppos + g_2be754 against the objects func_001B44D8 lists; on a hit
   moves *ppos to the far end of the segment inside the object and returns 1. */
extern "C" int func_0017D608(QW *ppos)
{
    CSTACKFRAME frame;
    CStackFrame_Construct(&frame);
    int cpso;
    GEOM **apso;
    func_001B44D8(&cpso, &apso);
    VectorHolder scaleFrom = VectorHolderFromMemory(g_2be750); // retail: lw rX,off(rY); qmtc2.ni rX
    QW posFrom = ScaleAddX(*ppos, g_2a2dc0, scaleFrom.m_q);
    VectorHolder scaleTo = VectorHolderFromMemory(g_2be754); // retail: lw rX,off(rY); qmtc2.ni rX
    QW posTo = ScaleAddX(*ppos, g_2a2dc0, scaleTo.m_q);
    LSG lsg;
    if (PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(0, posFrom, posTo, cpso, apso, &lsg)) {
        *ppos = lsg.apos[1];
        CStackFrame_Destructor(&frame, 2);
        return 1;
    }
    CStackFrame_Destructor(&frame, 2);
    return 0;
}
