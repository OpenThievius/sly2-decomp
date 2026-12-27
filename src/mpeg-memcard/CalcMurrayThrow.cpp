// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "murray.h"
#include "asega.h"
#include "carry.h"
#include "phys.h"
#include "xf.h"
#include "ps2inline.h"
#include "vu0inline.h"

extern QW g_2a2dc0;
extern float D_002C09C8;

extern "C" {
QW ConvertXfVec(XF *, XF *, QW);
int CSolveQuadratic__FfffPf(float, float, float, float *);
void SeekAsega(ASEGA *, int, float, float);
}

static inline float GLimit(float g, float gMin, float gMax)
{
    if (g < gMin)
        return gMin;
    if (gMax < g)
        return gMax;
    return g;
}

/* How the lifted object leaves Murray's hands. First lift (0): straight up at 2500, with an end velocity of -2000. Second lift (1): the time
   the object takes to fall from its place to the height of `posTarget` (within [D_002C09C8, *pdt]), the animation moved so its release falls at that
   time, and the velocities at the start and at the end of the flight corrected so that it lands on `posTarget` */
extern "C" void CalcMurrayThrow(MURRAY *pmurray, QW posTarget, float *ptRelease, float *pdt, QW *pvelStart, QW *pvelEnd)
{
    QW velStart, velEnd;
    switch (pmurray->field_0x144C) {
    case 0: {
        XF *pxfParent = ((CARRY *)pmurray->ploCarried)->pso->pxfLinear->pxfParent;
        velStart = ConvertXfVec(0, pxfParent, VectorScaleX(g_2a2dc0, VectorHolderFromFloat(2500.0f).m_q));
        velEnd = ConvertXfVec(0, pxfParent, VectorScaleX(g_2a2dc0, VectorHolderFromFloat(-2000.0f).m_q));
        break;
    }
    case 1: {
        float adt[2];
        SO *pso = ((CARRY *)pmurray->ploCarried)->pso;
        QW pos = pso->pxfLinear->mat.row[3];
        QW vel = pso->pxfLinear->vel;
        QW gravity = ConvertXfVec(0, pso->pxfLinear->pxfParent, pso->pphys->dvGravity);
        int croot = CSolveQuadratic__FfffPf(LaneZInGeneralRegister(gravity) * 0.5f, LaneZInGeneralRegister(vel),
                                            LaneZInGeneralRegister(pos) - LaneZInGeneralRegister(posTarget), adt);
        float dt;
        if (croot == 0)
            dt = D_002C09C8;
        else
            dt = GLimit(adt[croot - 1], D_002C09C8, *pdt);
        ASEGA *pasega = (ASEGA *)pmurray->field_0x1030;
        SeekAsega(pasega, 0, *ptRelease - dt * pasega->svtLocal, pasega->svtLocal);
        *pdt = dt;
        QW velLand = ScaleAddX(vel, gravity, VectorHolderFromFloat(dt).m_q);
        QW posLand = ScaleAddX(pos, VectorAdd(vel, velLand), VectorHolderFromFloat(dt * 0.5f).m_q);
        QW dvel = ScaleByReciprocalX(VectorSub(posTarget, posLand), VectorHolderFromFloat(dt).m_q);
        velStart = VectorAdd(vel, dvel);
        velEnd = VectorAdd(velLand, dvel);
        break;
    }
    }
    *pvelStart = velStart;
    *pvelEnd = velEnd;
}
