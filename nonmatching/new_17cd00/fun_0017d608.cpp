// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
struct LSG { QW pos; QW hit; char rest[0x40]; };
extern "C" float g_2be750;
extern "C" float g_2be754;
extern "C" QW g_2a2dc0;
extern "C" void *CStackFrame_Construct(void *);
extern "C" void CStackFrame_Destructor(void *, int);
struct GEOM;
extern "C" void func_001B44D8(int *, GEOM ***);
extern "C" void *PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(int, QW, QW, int, GEOM **, LSG *);

extern "C" int func_0017D608(QW *ppos)
{
    char frame[0x10];
    CStackFrame_Construct(frame);
    struct { int cpso; GEOM **apso; } hit;
    LSG lsg;
    VectorHolder scaleFrom;
    VectorHolder scaleTo;
    func_001B44D8(&hit.cpso, &hit.apso);
    scaleFrom = VectorHolderFromMemory(g_2be750); // retail: lw rX,off(rY); qmtc2.ni rX
    scaleTo = VectorHolderFromMemory(g_2be754); // retail: lw rX,off(rY); qmtc2.ni rX
    QW pos = *ppos;
    QW posTo = ScaleAddX(pos, g_2a2dc0, scaleTo.m_q);
    QW posFrom = ScaleAddX(pos, g_2a2dc0, scaleFrom.m_q);
    if (PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(0, posFrom, posTo, hit.cpso, hit.apso, &lsg)) {
        *ppos = lsg.hit;
        CStackFrame_Destructor(frame, 2);
        return 1;
    }
    CStackFrame_Destructor(frame, 2);
    return 0;
}
