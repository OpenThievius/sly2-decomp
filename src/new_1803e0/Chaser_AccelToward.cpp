// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
#include "pzo_hide.h"
#include "matrix3q.h"
#include "xf.h"
extern "C" QW g_2a2dc0;
extern "C" int LoadRotateMatrixRad(MATRIX3Q *, float, QW);
extern "C" void ConvertXfMat(MATRIX3Q *, XF *, void *, MATRIX3Q *);
extern "C" void AccelSoTowardMatSmooth__FP2SOfP7MATRIX3P3SMP(CHASER *, MATRIX3Q *, void *);
extern "C" void AddSoAcceleration(CHASER *, QW);
extern "C" void Chaser_AccelToward(CHASER *chaser)
{
    if (chaser->state != 4) {
        MATRIX3Q copy;
        MATRIX3Q mat;
        LoadRotateMatrixRad(&mat, chaser->radYaw, g_2a2dc0);
        copy = mat;
        if (chaser->state != 3) {
            ConvertXfMat(&mat, chaser->pxfAngular->pxfParent, 0, &copy);
            copy = mat;
        }
        AccelSoTowardMatSmooth__FP2SOfP7MATRIX3P3SMP(chaser, &copy, chaser->smp);
    }
    if (chaser->state == 3) {
        QW vecGoal = chaser->vecVelocity;
        QW vecCurrent = chaser->GetVelocityVec();
        QW diff = VectorSub(vecGoal, vecCurrent);
        VectorHolder speed = VectorHolderFromMemory(chaser->speedGain); // retail: lw rX,off(rY); qmtc2.ni rX
        AddSoAcceleration(chaser, VectorScaleX(diff, speed.m_q));
    }
}
