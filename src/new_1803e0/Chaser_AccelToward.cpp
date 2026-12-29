// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
#include "pzo_hide.h"
#include "matrix3q.h"
#include "xf.h"
extern "C" QW g_2a2dc0;
extern "C" int LoadRotateMatrixRad(MATRIX3Q *, float, QW);
extern "C" MATRIX3Q ConvertXfMat(XF *pxfFrom, XF *pxfTo, const MATRIX3Q *pmat);
extern "C" void AccelSoTowardMatSmooth__FP2SOfP7MATRIX3P3SMP(CHASER *, MATRIX3Q *, void *);
struct SO;
extern "C" void AddSoAcceleration(SO *pso, QW dv);
extern "C" void Chaser_AccelToward(CHASER *pchaser)
{
    if (pchaser->state != 4) {
        MATRIX3Q matGoal;
        {
        MATRIX3Q mat;
        LoadRotateMatrixRad(&mat, pchaser->radYaw, g_2a2dc0);
        matGoal = mat;
        }
        if (pchaser->state != 3) {
            matGoal = ConvertXfMat(pchaser->pxfAngular->pxfParent, 0, &matGoal);
        }
        AccelSoTowardMatSmooth__FP2SOfP7MATRIX3P3SMP(pchaser, &matGoal, pchaser->smp);
    }
    if (pchaser->state == 3) {
        QW vecGoal = pchaser->vecVelocity;
        QW vecCurrent = pchaser->GetVelocityVec();
        QW diff = VectorSub(vecGoal, vecCurrent);
        VectorHolder speed = VectorHolderFromMemory(pchaser->speedGain);
        AddSoAcceleration(pchaser, VectorScaleX(diff, speed.m_q));
    }
}
