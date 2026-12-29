// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "sohitturner.h"
#include "matrix3q.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "vu0class.h"
float GLimitAbs(float value, float limit);

extern "C" {
void UpdateSo(SO *);
struct LO;
s128 PosLoWorld(LO *plo);
float atan2f(float, float);
float RadNormalize__Ff(float);

MATRIX3Q LoadRotateMatrixRad(QW, float);
extern QW g_2a2dc0;
}

extern "C" void SoHitTurner_Update(SOHITTURNER *psohit, float dt)
{
    UpdateSo(psohit);
    if (psohit->fTouchQueued == 0 && psohit->tTouch <= g_2dded0.t)
        psohit->Slot82(0);
    if (psohit->ploTarget && psohit->dradTurn != 0.0f) {
        QW posTarget = PosLoWorld(psohit->ploTarget);
        QW dpos = VectorSub(posTarget, PosLoWorld(psohit));
        float radTarget = atan2f(LaneYInGeneralRegister(dpos), LaneX(dpos));
        QW vel = psohit->GetVelocityVec();
        float rad = RadNormalize__Ff(radTarget - atan2f(LaneYInGeneralRegister(vel), LaneX(vel)));
        float radTurn = GLimitAbs(rad, psohit->dradTurn * g_2dded0.dt);
        MATRIX3Q matApply;
        MATRIX3Q mat;
        matApply = LoadRotateMatrixRad(g_2a2dc0, radTurn);
        psohit->Slot35(TransformVector(vel, matApply.row[0], matApply.row[1], matApply.row[2]));
        // Bug: mat is read before anything sets it, so the matrix passed to Slot30 is built from whatever the stack holds.
        mat = TransformRows3(mat, matApply);
        psohit->Slot30(&mat);
    }
}
